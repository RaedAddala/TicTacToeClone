#include "ui/Layout.h"

#define TALL_BOARD 560.0f
#define WIDE_WIDTH 1280.0f
#define WIDE_HEIGHT 720.0f
#define WIDE_BOARD 608.0f
#define MENU_WIDTH 440.0f
#define MENU_HEIGHT 585.0f
#define OPTION_STEP 52.0f
#define CONTINUE_HEIGHT 84.0f // added to the menu by its Continue button

typedef struct
{
	float x, y, unit;
} Frame;

static SDL_FRect Place(Frame frame, float x, float y, float w, float h)
{
	return (SDL_FRect){frame.x + x * frame.unit, frame.y + y * frame.unit, w * frame.unit, h * frame.unit};
}

static Frame Centered(const Layout* layout, float w, float h)
{
	return (Frame){(layout->width - w * layout->unit) / 2, (layout->height - h * layout->unit) / 2, layout->unit};
}

void LayoutCompute(Layout* layout, const App* app, int width, int height)
{
	const float tall = SDL_min((float)width / DESIGN_WIDTH, (float)height / DESIGN_HEIGHT);
	const float wide = SDL_min((float)width / WIDE_WIDTH, (float)height / WIDE_HEIGHT);
	const float down = app->match ? CONTINUE_HEIGHT : 0;
	SDL_FRect* widget = layout->widget;
	Frame frame;

	layout->width = (float)width;
	layout->height = (float)height;
	layout->wide = wide * WIDE_BOARD > tall * TALL_BOARD;
	layout->unit = layout->wide ? wide : tall;
	if (layout->wide)
	{
		frame = Centered(layout, WIDE_WIDTH, WIDE_HEIGHT);
		layout->card[PLAYER_X] = Place(frame, 56, 40, 400, 72);
		layout->card[PLAYER_O] = Place(frame, 56, 124, 400, 72);
		layout->card[PLAYER_NONE] = Place(frame, 56, 208, 400, 64);
		layout->status = (SDL_FPoint){frame.x + 56 * wide, frame.y + 452 * wide};
		layout->board = Place(frame, 564, 56, WIDE_BOARD, WIDE_BOARD);
		widget[WIDGET_BACK] = Place(frame, 56, 632, 136, 48);
		widget[WIDGET_AGAIN] = Place(frame, 236, 632, 220, 48);
	}
	else
	{
		frame = Centered(layout, DESIGN_WIDTH, DESIGN_HEIGHT);
		layout->card[PLAYER_X] = Place(frame, 40, 32, 256, 72);
		layout->card[PLAYER_NONE] = Place(frame, 308, 32, 104, 72);
		layout->card[PLAYER_O] = Place(frame, 424, 32, 256, 72);
		layout->status = (SDL_FPoint){frame.x + 360 * tall, frame.y + 135 * tall};
		layout->board = Place(frame, 80, 176, TALL_BOARD, TALL_BOARD);
		widget[WIDGET_BACK] = Place(frame, 40, 764, 136, 48);
		widget[WIDGET_AGAIN] = Place(frame, 460, 764, 220, 48);
	}
	for (int cell = 0; cell < CELL_COUNT; cell++)
	{
		const float side = layout->board.w / BOARD_SIZE;
		widget[WIDGET_CELL + cell] = (SDL_FRect){layout->board.x + (float)(cell % BOARD_SIZE) * side,
		                                         layout->board.y + (float)(cell / BOARD_SIZE) * side, side, side};
	}

	frame = Centered(layout, MENU_WIDTH, MENU_HEIGHT + down);
	layout->logo = Place(frame, 124, 0, 192, 92);
	layout->title = (SDL_FPoint){frame.x + 220 * frame.unit, frame.y + 137 * frame.unit};
	layout->panel = Place(frame, 0, 293 + down, MENU_WIDTH, 220);
	widget[WIDGET_CONTINUE] = Place(frame, 0, 197, MENU_WIDTH, 72);
	widget[WIDGET_PLAY] = Place(frame, 0, 197 + down, MENU_WIDTH, 72);
	for (int i = WIDGET_FIRST_MOVE; i <= WIDGET_ANIMATIONS; i++)
		widget[i] = Place(frame, 8, 301 + down + (float)(i - WIDGET_FIRST_MOVE) * OPTION_STEP, 424, 48);
	widget[WIDGET_QUIT] = Place(frame, 0, 537 + down, 128, 48);
}

Widget LayoutHit(const Layout* layout, const App* app, float x, float y)
{
	const SDL_FPoint point = {x, y};
	const bool game = app->screen == SCREEN_GAME;
	const int first = game ? WIDGET_CELL : AppMenuTop(app), end = game ? WIDGET_CONTINUE : WIDGET_COUNT;
	for (int i = first; i < end; i++)
		if (SDL_PointInRectFloat(&point, &layout->widget[i])) return (Widget)i;
	return WIDGET_NONE;
}
