#include "screens/MenuScreen.h"
#include "draw/Draw.h"
#include "draw/Text.h"
#include "screens/Paint.h"
#include "screens/Style.h"

static const char* const FIRST_MOVES[FIRST_COUNT] = {"X", "O", "ALTERNATE"};
static const char* const LENGTHS[LENGTH_COUNT] = {"ENDLESS", "FIRST TO 3", "FIRST TO 5"};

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

// The large buttons at the top. The primary one is what Enter does.
static void DrawStart(const App* app, const Layout* layout, Widget widget, const char* label, const char* detail)
{
	const float u = layout->unit;
	const bool primary = widget == AppMenuTop(app);
	const SDL_FRect rect = layout->widget[widget];
	const SDL_Color fill = DrawMix(primary ? AMBER : SURFACE, primary ? WHITE : GRID, 0.35f * PaintLift(app, widget));
	const float y = rect.y + rect.h / 2;
	PaintPanel(rect, 10 * u, fill, PaintOutline(app, widget, primary ? fill : EDGE), 2 * u, primary ? 10 * u : 0);
	TextDraw(label, 20 * u, rect.x + 22 * u, y - 11 * u, 0, primary ? GROUND : TEXT);
	TextDraw(detail, 14 * u, rect.x + 22 * u, y + 12 * u, 0, primary ? AMBER_INK : MUTED);
	if (primary)
		PaintKeycap(layout, "Enter", rect.x + rect.w - 22 * u - PaintKeycapWidth(layout, "Enter"), y, fill, true);
}

void MenuScreenDraw(const App* app, const Layout* layout)
{
	const float u = layout->unit;
	const SDL_FRect logo = layout->logo, quit = layout->widget[WIDGET_QUIT];
	char score[40];

	PaintMark(PLAYER_X, (SDL_FRect){logo.x, logo.y, logo.h, logo.h}, 0.11f, 1, GROUND, 1, true);
	PaintMark(PLAYER_O, (SDL_FRect){logo.x + logo.w - logo.h, logo.y, logo.h, logo.h}, 0.11f, 1, GROUND, 1, true);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x - 3 * u, layout->title.y, 0.5f, MARK[PLAYER_X]);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x + 3 * u, layout->title.y, 0.5f, MARK[PLAYER_O]);
	TextDraw("TIC-TAC-TOE", 52 * u, layout->title.x, layout->title.y, 0.5f, WHITE);

	if (app->match)
	{
		SDL_snprintf(score, sizeof score, "X %d, O %d, draws %d", app->score[PLAYER_X], app->score[PLAYER_O],
		             app->score[PLAYER_NONE]);
		DrawStart(app, layout, WIDGET_CONTINUE, "CONTINUE", score);
		DrawStart(app, layout, WIDGET_PLAY, "NEW MATCH", "The scores go back to zero");
	}
	else
		DrawStart(app, layout, WIDGET_PLAY, "TWO PLAYERS", "Share this mouse and keyboard");

	PaintPanel(layout->panel, 12 * u, SURFACE, EDGE, 2 * u, 0);
	DrawOption(app, layout, WIDGET_FIRST_MOVE, "FIRST MOVE", FIRST_MOVES[app->options.first_move]);
	DrawOption(app, layout, WIDGET_LENGTH, "MATCH", LENGTHS[app->options.length]);
	DrawOption(app, layout, WIDGET_SOUND, "SOUND", app->options.sound ? "ON" : "OFF");
	DrawOption(app, layout, WIDGET_ANIMATIONS, "ANIMATIONS", app->options.animations ? "ON" : "OFF");

	PaintButton(app, layout, WIDGET_QUIT, "QUIT", "Esc", false);
	TextDraw("ARROWS MOVE, ENTER SELECTS", 13 * u, layout->panel.x + layout->panel.w, quit.y + quit.h / 2, 1, MUTED);
}
