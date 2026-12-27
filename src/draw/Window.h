#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>

bool WindowOpen(const char* title, int width, int height); // on failure the reason is in SDL_GetError()
void WindowClose(void);
void WindowSize(int* width, int* height); // in pixels
void WindowToPixels(SDL_Event* event);    // changes the mouse position from window units to pixels
void WindowPresent(void);
void WindowToggleFullscreen(void);
SDL_Renderer* WindowRenderer(void);
