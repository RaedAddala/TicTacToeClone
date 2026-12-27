#include "ui/Input.h"

static bool IsCell(Widget widget)
{
	return widget >= WIDGET_CELL && widget < WIDGET_CELL + CELL_COUNT;
}

// The mouse is at (x, y), or outside the window at (-1, -1).
static bool Point(App* app, const Layout* layout, float x, float y)
{
	const Widget focus = LayoutHit(layout, app, x, y);
	const bool same = focus == app->focus && !app->keyboard;
	app->mouse = (SDL_FPoint){x, y};
	app->focus = focus;
	app->keyboard = false;
	return !same;
}

static bool Activate(App* app, const Layout* layout, Widget widget)
{
	const Screen screen = app->screen;
	AppActivate(app, widget);
	if (app->screen != screen && !app->keyboard) Point(app, layout, app->mouse.x, app->mouse.y);
	return true;
}

// The arrow keys walk the board in a game and the rows of the menu; Left and Right change a menu option.
static bool Move(App* app, const Layout* layout, int dx, int dy)
{
	const int cell = app->focus - WIDGET_CELL, row = cell / BOARD_SIZE + dy, col = cell % BOARD_SIZE + dx;
	const bool chosen = app->keyboard && app->focus != WIDGET_NONE;
	if (app->screen == SCREEN_MENU)
	{
		const bool option = app->focus >= WIDGET_FIRST_MOVE && app->focus <= WIDGET_ANIMATIONS;
		if (dx) return chosen && option && Activate(app, layout, app->focus);
		app->focus =
			chosen ? (Widget)SDL_clamp((int)app->focus + dy, (int)AppMenuTop(app), WIDGET_QUIT) : AppMenuTop(app);
	}
	else if (!IsCell(app->focus))
		app->focus = (Widget)(WIDGET_CELL + CELL_COUNT / 2);
	else if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE)
		app->focus = (Widget)(WIDGET_CELL + row * BOARD_SIZE + col);
	app->keyboard = true;
	return true;
}

static bool HandleKey(App* app, const Layout* layout, const SDL_KeyboardEvent* key)
{
	const bool game = app->screen == SCREEN_GAME;
	switch (key->key)
	{
	case SDLK_UP: return Move(app, layout, 0, -1);
	case SDLK_DOWN: return Move(app, layout, 0, 1);
	case SDLK_LEFT: return Move(app, layout, -1, 0);
	case SDLK_RIGHT: return Move(app, layout, 1, 0);
	case SDLK_ESCAPE: return !key->repeat && Activate(app, layout, game ? WIDGET_BACK : WIDGET_QUIT);
	case SDLK_R:
		if (!game || key->repeat) return false;
		return Activate(app, layout, app->game.state == STATE_PLAYING ? WIDGET_AGAIN : WIDGET_NONE);
	case SDLK_RETURN:
	case SDLK_KP_ENTER:
	case SDLK_SPACE:
		if (key->repeat) return false;
		if (game) return Activate(app, layout, IsCell(app->focus) ? app->focus : WIDGET_NONE);
		return Activate(app, layout, app->keyboard && app->focus != WIDGET_NONE ? app->focus : AppMenuTop(app));
	default: return false;
	}
}

bool InputHandle(App* app, const Layout* layout, const SDL_Event* event)
{
	switch (event->type)
	{
	case SDL_EVENT_QUIT: app->quit = true; return false;
	case SDL_EVENT_KEY_DOWN: return HandleKey(app, layout, &event->key);
	case SDL_EVENT_MOUSE_MOTION:
		return event->motion.which != SDL_TOUCH_MOUSEID && Point(app, layout, event->motion.x, event->motion.y);
	case SDL_EVENT_WINDOW_MOUSE_LEAVE: return Point(app, layout, -1, -1);
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
		if (event->button.button != SDL_BUTTON_LEFT) return false;
		app->pressed = LayoutHit(layout, app, event->button.x, event->button.y);
		return true;
	case SDL_EVENT_MOUSE_BUTTON_UP:
	{
		const Widget target = app->pressed;
		if (event->button.button != SDL_BUTTON_LEFT) return false;
		app->pressed = WIDGET_NONE;
		if (target == WIDGET_NONE || target != LayoutHit(layout, app, event->button.x, event->button.y)) return true;
		return Activate(app, layout, target);
	}
	default: return false;
	}
}
