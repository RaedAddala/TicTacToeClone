#include "screens/MenuScreen.h"
#include "draw/Draw.h"
#include "draw/Text.h"
#include "screens/Paint.h"
#include "screens/Style.h"

static const char* const FIRST_MOVES[FIRST_COUNT] = {"X", "O", "ALTERNATE"};

// A row of the menu that shows its value; activating it moves to the next one.
static void DrawOption(const App* app, const Layout* layout, Widget widget, const char* label, const char* value)
{
	const float u = layout->unit;
	const SDL_FRect row = layout->widget[widget];
	const SDL_Color fill = DrawMix(SURFACE, GRID, 0.35f * PaintLift(app, widget));
	const float y = row.y + row.h / 2, width = TextWidth(value, 14 * u) + 24 * u, x = row.x + row.w - 8 * u - width;
	PaintPanel(row, 0, fill, PaintOutline(app, widget, fill), 2 * u, 0);
	TextDraw(label, 15 * u, row.x + 14 * u, y, 0, TEXT);
	PaintPanel((SDL_FRect){x, y - 16 * u, width, 32 * u}, 0, GROUND, AMBER, SDL_max(u, 1.0f), 0);
	TextDraw(value, 14 * u, x + width / 2, y, 0.5f, AMBER);
}

void MenuScreenDraw(const App* app, const Layout* layout)
{
	const float u = layout->unit;
	const SDL_FRect logo = layout->logo, play = layout->widget[WIDGET_PLAY], quit = layout->widget[WIDGET_QUIT];
	const SDL_Color fill = DrawMix(AMBER, WHITE, 0.35f * PaintLift(app, WIDGET_PLAY));
	const float y = play.y + play.h / 2, keycap = PaintKeycapWidth(layout, "Enter");

	PaintMark(PLAYER_X, (SDL_FRect){logo.x, logo.y, logo.h, logo.h}, 0.11f, 1, GROUND, 1, true);
	PaintMark(PLAYER_O, (SDL_FRect){logo.x + logo.w - logo.h, logo.y, logo.h, logo.h}, 0.11f, 1, GROUND, 1, true);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x - 3 * u, layout->title.y, 0.5f, MARK[PLAYER_X]);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x + 3 * u, layout->title.y, 0.5f, MARK[PLAYER_O]);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x, layout->title.y, 0.5f, WHITE);

	PaintPanel(play, 10 * u, fill, PaintOutline(app, WIDGET_PLAY, fill), 2 * u, 10 * u);
	TextDraw("TWO PLAYERS", 20 * u, play.x + 22 * u, y - 11 * u, 0, GROUND);
	TextDraw("Share this mouse and keyboard", 14 * u, play.x + 22 * u, y + 12 * u, 0, AMBER_INK);
	PaintKeycap(layout, "Enter", play.x + play.w - 22 * u - keycap, y, fill, true);

	PaintPanel(layout->panel, 12 * u, SURFACE, EDGE, 2 * u, 0);
	DrawOption(app, layout, WIDGET_FIRST_MOVE, "FIRST MOVE", FIRST_MOVES[app->first_move]);
	DrawOption(app, layout, WIDGET_ANIMATIONS, "ANIMATIONS", app->animations ? "ON" : "OFF");

	PaintButton(app, layout, WIDGET_QUIT, "QUIT", "Esc", false);
	TextDraw("ARROWS MOVE, ENTER SELECTS", 13 * u, play.x + play.w, quit.y + quit.h / 2, 1, MUTED);
}
