#include "screens/GameScreen.h"
#include "draw/Draw.h"
#include "draw/Text.h"
#include "screens/Paint.h"
#include "screens/Style.h"

static void DrawScore(const App* app, Player player, float size, float x, float y, float align)
{
	const Game* game = &app->game;
	const int needed = player == PLAYER_NONE ? 0 : AppWinsNeeded(app);
	char text[24];
	float bump = 0;
	if (game->state != STATE_PLAYING && game->winner == player)
	{
		const float t = AppProgress(app, app->over_at + WIN_DELAY_MS, BUMP_MS);
		bump = t < 0.4f ? t / 0.4f : (1 - t) / 0.6f;
	}
	if (needed > 0)
		SDL_snprintf(text, sizeof text, "%d/%d", app->score[player], needed);
	else
		SDL_snprintf(text, sizeof text, "%02d", app->score[player]);
	TextDraw(text, size * (1 + 0.25f * bump), x, y, align, TEXT);
}

static void DrawCard(const App* app, const Layout* layout, Player player)
{
	const float u = layout->unit;
	const Game* game = &app->game;
	const SDL_FRect card = layout->card[player];
	const float y = card.y + card.h / 2;
	const bool over = game->state != STATE_PLAYING;
	const bool lit = over ? game->state == STATE_WON && game->winner == player : game->turn == player;
	PaintPanel(card, 12 * u, SURFACE, lit ? MARK[player] : EDGE, 2 * u, lit ? 10 * u : 0);
	PaintMark(player, (SDL_FRect){card.x + 16 * u, y - 18 * u, 36 * u, 36 * u}, ICON_WEIGHT, 1, SURFACE, 1, true);
	TextDraw(player == PLAYER_X ? "PLAYER X" : "PLAYER O", 13 * u, card.x + 64 * u, y - 10 * u, 0, MUTED);
	if (lit) TextDraw(over ? "WINNER" : "TO MOVE", 13 * u, card.x + 64 * u, y + 10 * u, 0, MARK[player]);
	DrawScore(app, player, 40 * u, card.x + card.w - 18 * u, y, 1);
}

static void DrawDraws(const App* app, const Layout* layout)
{
	const float u = layout->unit;
	const SDL_FRect card = layout->card[PLAYER_NONE];
	const float x = card.x + card.w / 2, y = card.y + card.h / 2;
	PaintPanel(card, 12 * u, SURFACE, EDGE, 2 * u, 0);
	if (layout->wide)
	{
		TextDraw("DRAWS", 13 * u, card.x + 18 * u, y, 0, MUTED);
		DrawScore(app, PLAYER_NONE, 28 * u, card.x + card.w - 18 * u, y, 1);
		return;
	}
	TextDraw("DRAWS", 13 * u, x, y - 16 * u, 0.5f, MUTED);
	DrawScore(app, PLAYER_NONE, 28 * u, x, y + 10 * u, 0.5f);
}

static void DrawStatus(const App* app, const Layout* layout)
{
	const Game* game = &app->game;
	const float size = (layout->wide ? 32 : 24) * layout->unit, align = layout->wide ? 0 : 0.5f;
	const char* text = game->turn == PLAYER_X ? "X TO PLAY" : "O TO PLAY";
	SDL_Color color = MARK[game->turn];
	if (game->state == STATE_WON)
	{
		if (AppMatchOver(app))
			text = game->winner == PLAYER_X ? "X WINS THE MATCH" : "O WINS THE MATCH";
		else
			text = game->winner == PLAYER_X ? "X WINS THE ROUND" : "O WINS THE ROUND";
		color = AMBER;
	}
	else if (game->state == STATE_TIE)
	{
		text = "DRAW";
		color = TEXT;
	}
	TextDraw(text, size, layout->status.x, layout->status.y, align, color);
}

// How strongly a mark shows: full while playing, fainter once the round is over and it is not on a winning line.
static float Strength(const Game* game, int cell, float settled)
{
	float rest = 1;
	if (game->state == STATE_TIE) rest = TIED;
	if (game->state == STATE_WON && !(game->win_cells >> cell & 1u)) rest = DIMMED;
	return 1 + (rest - 1) * settled;
}

static void DrawWinBars(const Layout* layout, const Game* game, float progress, float strength)
{
	const float u = layout->unit, side = layout->board.w / BOARD_SIZE;
	if (progress <= 0 || strength <= 0) return;
	for (int i = 0; i < LINE_COUNT; i++)
	{
		const SDL_FRect first = layout->widget[WIDGET_CELL + LINES[i][0]];
		const SDL_FRect last = layout->widget[WIDGET_CELL + LINES[i][BOARD_SIZE - 1]];
		const float dx = last.x - first.x, dy = last.y - first.y;
		const float x = first.x + side / 2 - dx * WIN_BAR_REACH, y = first.y + side / 2 - dy * WIN_BAR_REACH;
		const float length = (1 + 2 * WIN_BAR_REACH) * progress, bx = x + dx * length, by = y + dy * length;
		if (!(game->win_lines >> i & 1u)) continue;
		DrawCapsule(x, y, bx, by, 5 * u, DrawMix(GROUND, AMBER, strength), 14 * u);
		DrawCapsule(x, y, bx, by, 5 * u * CORE, DrawMix(GROUND, DrawMix(AMBER, WHITE, 0.8f), strength), 0);
	}
}

// The corners of a square: the keyboard cursor.
static void DrawReticle(SDL_FRect box, float length, float thickness, SDL_Color color)
{
	for (int corner = 0; corner < 4; corner++)
	{
		const bool right = corner % 2, bottom = corner / 2;
		const float x = box.x + (right ? box.w : 0), y = box.y + (bottom ? box.h : 0);
		DrawRect((SDL_FRect){x - (right ? length : 0), y - (bottom ? thickness : 0), length, thickness}, color);
		DrawRect((SDL_FRect){x - (right ? thickness : 0), y - (bottom ? length : 0), thickness, length}, color);
	}
}

static void DrawBoard(const App* app, const Layout* layout)
{
	const float u = layout->unit;
	const Game* game = &app->game;
	const SDL_FRect board = layout->board;
	const bool playing = game->state == STATE_PLAYING;
	const float settled = AppProgress(app, app->over_at + WIN_DELAY_MS, DIM_MS);
	const float fade = 1 - AppProgress(app, app->round_at, FADE_MS);

	PaintPanel(Inflate(board, 12 * u), 16 * u, GROUND, EDGE, 2 * u, 0);
	for (int i = 1; i < BOARD_SIZE; i++)
	{
		const float offset = (float)i * board.w / BOARD_SIZE, inset = 10 * u;
		DrawCapsule(board.x + offset, board.y + inset, board.x + offset, board.y + board.h - inset, 2 * u, GRID, 8 * u);
		DrawCapsule(board.x + inset, board.y + offset, board.x + board.w - inset, board.y + offset, 2 * u, GRID, 8 * u);
	}
	for (int cell = 0; cell < CELL_COUNT; cell++)
	{
		const Widget widget = (Widget)(WIDGET_CELL + cell);
		const SDL_FRect box = Inflate(layout->widget[widget], -10 * u);
		const Player mark = game->board[cell], old = app->faded.board[cell];
		const float heat = app->heat[widget];
		SDL_Color ground = GROUND;
		if (mark == PLAYER_NONE && !app->keyboard && heat > 0)
		{
			ground = DrawMix(GROUND, GRID, 0.16f * heat);
			DrawRect(box, ground);
		}
		if (app->keyboard && playing && app->focus == widget)
			DrawReticle(Inflate(box, -6 * u), 26 * u, 3 * u, MARK[game->turn]);
		if (mark != PLAYER_NONE)
		{
			const float drawn = AppProgress(app, app->placed_at[cell], mark == PLAYER_X ? MARK_X_MS : MARK_O_MS);
			PaintMark(mark, box, MARK_WEIGHT, Ease(drawn), ground, Strength(game, cell, settled), true);
			continue;
		}
		if (old != PLAYER_NONE && fade > 0)
			PaintMark(old, box, MARK_WEIGHT, 1, ground, fade * Strength(&app->faded, cell, 1), true);
		if (playing && heat > 0) PaintMark(game->turn, box, MARK_WEIGHT, 1, ground, GHOST * heat, false);
	}
	DrawWinBars(layout, &app->faded, 1, fade);
	DrawWinBars(layout, game, Ease(AppProgress(app, app->over_at + WIN_DELAY_MS, WIN_MS)), 1);
}

void GameScreenDraw(const App* app, const Layout* layout)
{
	const bool over = app->game.state != STATE_PLAYING;
	const char* again = AppMatchOver(app) ? "NEW MATCH" : "PLAY AGAIN";
	DrawCard(app, layout, PLAYER_X);
	DrawCard(app, layout, PLAYER_O);
	DrawDraws(app, layout);
	DrawStatus(app, layout);
	DrawBoard(app, layout);
	PaintButton(app, layout, WIDGET_BACK, "MENU", "Esc", false);
	PaintButton(app, layout, WIDGET_AGAIN, over ? again : "RESTART ROUND", over ? "Enter" : "R", over);
}
