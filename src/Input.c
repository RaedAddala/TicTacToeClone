#include "Input.h"
#include "Render.h"

#define RESTART_LOCK_MS 400

void InputInit(Input* input, Game* game)
{
	*input = (Input){.cursor = -1, .pressed = -1, .first = PLAYER_X};
	GameInit(game, input->first);
}

static InputResult Restart(Input* input, Game* game)
{
	if (game->state != STATE_PLAYING) input->first = input->first == PLAYER_X ? PLAYER_O : PLAYER_X;
	GameInit(game, input->first);
	input->pressed = -1;
	return INPUT_GAME_CHANGED;
}

// A click or key press on a cell: play there, or start a new game once the result has been on screen long enough.
static InputResult Activate(Input* input, Game* game, int cell, Uint32 now)
{
	if (game->state != STATE_PLAYING)
		return now - input->game_over_at >= RESTART_LOCK_MS ? Restart(input, game) : INPUT_NONE;
	if (!GamePlay(game, cell)) return INPUT_NONE;
	if (game->state != STATE_PLAYING) input->game_over_at = now;
	return INPUT_GAME_CHANGED;
}

static InputResult MoveCursor(Input* input, int cell)
{
	if (cell == input->cursor) return INPUT_NONE;
	input->cursor = cell;
	return INPUT_CURSOR_MOVED;
}

static InputResult StepCursor(Input* input, int rows, int cols)
{
	if (input->cursor < 0) return MoveCursor(input, CELL_COUNT / 2);
	const int row = input->cursor / BOARD_SIZE + rows, col = input->cursor % BOARD_SIZE + cols;
	if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) return INPUT_NONE;
	return MoveCursor(input, row * BOARD_SIZE + col);
}

static InputResult HandleKey(Input* input, Game* game, const SDL_KeyboardEvent* key)
{
	switch (key->keysym.sym)
	{
	case SDLK_ESCAPE: return INPUT_QUIT;
	case SDLK_r: return Restart(input, game);
	case SDLK_UP: return StepCursor(input, -1, 0);
	case SDLK_DOWN: return StepCursor(input, 1, 0);
	case SDLK_LEFT: return StepCursor(input, 0, -1);
	case SDLK_RIGHT: return StepCursor(input, 0, 1);
	case SDLK_RETURN:
	case SDLK_KP_ENTER:
	case SDLK_SPACE: return key->repeat ? INPUT_NONE : Activate(input, game, input->cursor, key->timestamp);
	default: return INPUT_NONE;
	}
}

InputResult InputHandle(Input* input, Game* game, const SDL_Event* event)
{
	switch (event->type)
	{
	case SDL_QUIT: return INPUT_QUIT;
	case SDL_KEYDOWN: return HandleKey(input, game, &event->key);
	case SDL_MOUSEMOTION:
		if (event->motion.which == SDL_TOUCH_MOUSEID) return INPUT_NONE;
		return MoveCursor(input, RenderCellAt(event->motion.x, event->motion.y));
	case SDL_WINDOWEVENT: return event->window.event == SDL_WINDOWEVENT_LEAVE ? MoveCursor(input, -1) : INPUT_NONE;
	case SDL_MOUSEBUTTONDOWN:
		if (event->button.button == SDL_BUTTON_LEFT) input->pressed = RenderCellAt(event->button.x, event->button.y);
		return INPUT_NONE;
	case SDL_MOUSEBUTTONUP:
	{
		if (event->button.button != SDL_BUTTON_LEFT) return INPUT_NONE;
		const int cell = input->pressed;
		input->pressed = -1;
		if (cell < 0 || cell != RenderCellAt(event->button.x, event->button.y)) return INPUT_NONE;
		return Activate(input, game, cell, event->button.timestamp);
	}
	default: return INPUT_NONE;
	}
}
