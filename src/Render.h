#pragma once
#include <SDL.h>
#include <stdbool.h>
#include "Game.h"

// On failure the functions return false and leave the reason in SDL_GetError().
bool RenderInit(void);
void RenderQuit(void);
bool Render(const Game* game, int cursor);
void RenderTitle(const Game* game);
int RenderCellAt(int x, int y);                 // cell under a point of the board, or -1
bool RenderHandleEvent(const SDL_Event* event); // true when the window needs a redraw
