#include "Render.h"
#include "SDL2_gfxPrimitives.h"

#define CANVAS_WIDTH 1280
#define CANVAS_HEIGHT 640
#define MIN_WINDOW_WIDTH 320
#define MIN_WINDOW_HEIGHT 160
#define CELL_SIDE ((CANVAS_WIDTH < CANVAS_HEIGHT ? CANVAS_WIDTH : CANVAS_HEIGHT) / BOARD_SIZE)
#define MARK_HALF_SIZE (CELL_SIDE / 4)
#define O_HALF_THICKNESS 7
#define X_THICKNESS 12
#define GRID_THICKNESS 3
#define FRAME_INSET 12

static const SDL_Color BACKGROUND = {0, 0, 0, 255};
static const SDL_Color GRID_COLOR = {255, 255, 255, 255};
static const SDL_Color TIE_COLOR = {78, 70, 75, 255};
static const SDL_Color BRIGHT[] = {[PLAYER_X] = {255, 10, 10, 255}, [PLAYER_O] = {10, 10, 255, 255}};
static const SDL_Color DIM[] = {[PLAYER_X] = {95, 4, 4, 255}, [PLAYER_O] = {4, 4, 95, 255}};

static SDL_Window* window;
static SDL_Renderer* renderer;
static SDL_Texture* canvas;

bool RenderInit(void)
{
	if (SDL_Init(SDL_INIT_VIDEO)) return false;
	window = SDL_CreateWindow("TicTacToe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, CANVAS_WIDTH, CANVAS_HEIGHT,
	                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	if (!window) return false;
	SDL_SetWindowMinimumSize(window, MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
	return renderer && SDL_RenderSetLogicalSize(renderer, CANVAS_WIDTH, CANVAS_HEIGHT) == 0;
}

void RenderQuit(void)
{
	if (canvas) SDL_DestroyTexture(canvas);
	if (renderer) SDL_DestroyRenderer(renderer);
	if (window) SDL_DestroyWindow(window);
	canvas = NULL;
	renderer = NULL;
	window = NULL;
	SDL_Quit();
}

int RenderCellAt(int x, int y)
{
	if (x < 0 || x >= CANVAS_WIDTH || y < 0 || y >= CANVAS_HEIGHT) return -1;
	return y * BOARD_SIZE / CANVAS_HEIGHT * BOARD_SIZE + x * BOARD_SIZE / CANVAS_WIDTH;
}

bool RenderHandleEvent(const SDL_Event* event)
{
	switch (event->type)
	{
	case SDL_RENDER_DEVICE_RESET:
		if (canvas) SDL_DestroyTexture(canvas);
		canvas = NULL;
		return true;
	case SDL_RENDER_TARGETS_RESET: return true;
	case SDL_WINDOWEVENT:
		return event->window.event == SDL_WINDOWEVENT_EXPOSED || event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED ||
		       event->window.event == SDL_WINDOWEVENT_RESTORED;
	default: return false;
	}
}

void RenderTitle(const Game* game)
{
	const char* title = "TicTacToe - Tie, click or press R";
	if (game->state == STATE_WON)
		title =
			game->winner == PLAYER_X ? "TicTacToe - X wins, click or press R" : "TicTacToe - O wins, click or press R";
	else if (game->state == STATE_PLAYING)
		title = game->turn == PLAYER_X ? "TicTacToe - X to play" : "TicTacToe - O to play";
	SDL_SetWindowTitle(window, title);
}

static void SetColor(SDL_Color color)
{
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
}

static void DrawGrid(SDL_Color color)
{
	SetColor(color);
	for (int i = 1; i < BOARD_SIZE; i++)
	{
		const int x = i * CANVAS_WIDTH / BOARD_SIZE - GRID_THICKNESS / 2;
		const int y = i * CANVAS_HEIGHT / BOARD_SIZE - GRID_THICKNESS / 2;
		SDL_RenderFillRect(renderer, &(SDL_Rect){x, 0, GRID_THICKNESS, CANVAS_HEIGHT});
		SDL_RenderFillRect(renderer, &(SDL_Rect){0, y, CANVAS_WIDTH, GRID_THICKNESS});
	}
}

static void DrawMark(Player mark, int cell, SDL_Color color)
{
	const int x = (2 * (cell % BOARD_SIZE) + 1) * CANVAS_WIDTH / (2 * BOARD_SIZE);
	const int y = (2 * (cell / BOARD_SIZE) + 1) * CANVAS_HEIGHT / (2 * BOARD_SIZE);
	const Sint16 left = (Sint16)(x - MARK_HALF_SIZE), right = (Sint16)(x + MARK_HALF_SIZE);
	const Sint16 top = (Sint16)(y - MARK_HALF_SIZE), bottom = (Sint16)(y + MARK_HALF_SIZE);
	if (mark == PLAYER_O)
	{
		filledCircleRGBA(renderer, (Sint16)x, (Sint16)y, MARK_HALF_SIZE + O_HALF_THICKNESS, color.r, color.g, color.b,
		                 color.a);
		filledCircleRGBA(renderer, (Sint16)x, (Sint16)y, MARK_HALF_SIZE - O_HALF_THICKNESS, BACKGROUND.r, BACKGROUND.g,
		                 BACKGROUND.b, BACKGROUND.a);
	}
	else
	{
		thickLineRGBA(renderer, left, top, right, bottom, X_THICKNESS, color.r, color.g, color.b, color.a);
		thickLineRGBA(renderer, right, top, left, bottom, X_THICKNESS, color.r, color.g, color.b, color.a);
	}
}

// Marks the cursor on a cell that is already taken, where no ghost mark can show it.
static void DrawFrame(int cell, SDL_Color color)
{
	const int col = cell % BOARD_SIZE, row = cell / BOARD_SIZE;
	const int left = col * CANVAS_WIDTH / BOARD_SIZE, right = (col + 1) * CANVAS_WIDTH / BOARD_SIZE;
	const int top = row * CANVAS_HEIGHT / BOARD_SIZE, bottom = (row + 1) * CANVAS_HEIGHT / BOARD_SIZE;
	SetColor(color);
	for (int i = FRAME_INSET; i < FRAME_INSET + GRID_THICKNESS; i++)
		SDL_RenderDrawRect(renderer, &(SDL_Rect){left + i, top + i, right - left - 2 * i, bottom - top - 2 * i});
}

static SDL_Color GridColor(const Game* game)
{
	switch (game->state)
	{
	case STATE_WON: return BRIGHT[game->winner];
	case STATE_TIE: return TIE_COLOR;
	case STATE_PLAYING: break;
	}
	return GRID_COLOR;
}

static SDL_Color MarkColor(const Game* game, int cell)
{
	switch (game->state)
	{
	case STATE_WON: return (game->win_cells >> cell & 1u) ? BRIGHT[game->winner] : DIM[game->winner];
	case STATE_TIE: return TIE_COLOR;
	case STATE_PLAYING: break;
	}
	return BRIGHT[game->board[cell]];
}

bool Render(const Game* game, int cursor)
{
	if (!canvas)
		canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, CANVAS_WIDTH,
		                           CANVAS_HEIGHT);
	if (!canvas) return false;

	SDL_SetRenderTarget(renderer, canvas);
	SetColor(BACKGROUND);
	SDL_RenderClear(renderer);
	DrawGrid(GridColor(game));
	if (game->state == STATE_PLAYING && cursor >= 0)
	{
		if (game->board[cursor] == PLAYER_NONE)
			DrawMark(game->turn, cursor, DIM[game->turn]);
		else
			DrawFrame(cursor, DIM[game->turn]);
	}
	for (int cell = 0; cell < CELL_COUNT; cell++)
		if (game->board[cell] != PLAYER_NONE) DrawMark(game->board[cell], cell, MarkColor(game, cell));

	SDL_SetRenderTarget(renderer, NULL);
	SetColor(BACKGROUND);
	SDL_RenderClear(renderer);
	SDL_RenderCopy(renderer, canvas, NULL, NULL);
	SDL_RenderPresent(renderer);
	return true;
}
