#pragma once

#include "Game.h"

#define W_WIDTH 1280
#define W_HEIGHT 640

// Defined in Render.c
extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;
extern const float CELL_WIDTH;
extern const float CELL_HEIGHT;

// As I only need one window and one renderer It seemed easier and more convinient to make them global variables
// Defined in Render.c
extern SDL_Window* Window;
extern SDL_Renderer* Renderer;
extern SDL_Texture* Canvas;
void Render(int hoverCell);
