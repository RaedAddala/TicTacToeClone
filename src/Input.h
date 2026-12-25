#pragma once
#include <SDL.h>
#include "Game.h"

typedef enum
{
	INPUT_NONE,
	INPUT_CURSOR_MOVED,
	INPUT_GAME_CHANGED,
	INPUT_QUIT
} InputResult;

typedef struct
{
	int cursor;  // cell under the mouse or chosen with the arrow keys, or -1
	int pressed; // cell where the left button went down, or -1
	Uint32 game_over_at;
	Player first;
} Input;

void InputInit(Input* input, Game* game);
InputResult InputHandle(Input* input, Game* game, const SDL_Event* event);
