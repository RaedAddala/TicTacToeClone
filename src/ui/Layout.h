#pragma once
#include <SDL3/SDL.h>
#include "core/App.h"

// The size of the tall design, in design pixels. The window opens at this size.
#define DESIGN_WIDTH 720
#define DESIGN_HEIGHT 840

// Every position on screen, in window pixels. Drawing and hit-testing both read it.
typedef struct
{
	float width, height; // the window
	float unit;          // window pixels per design pixel
	bool wide;           // the scores sit beside the board instead of above it
	SDL_FRect board;
	SDL_FRect card[3]; // indexed by Player; PLAYER_NONE is the draws card
	SDL_FPoint status; // middle of the status line, or its left end when wide
	SDL_FRect logo, panel;
	SDL_FPoint title;
	SDL_FRect widget[WIDGET_COUNT];
} Layout;

void LayoutCompute(Layout* layout, const App* app, int width, int height);
Widget LayoutHit(const Layout* layout, const App* app, float x, float y);
