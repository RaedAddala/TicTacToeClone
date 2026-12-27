#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>

bool WindowOpen(const char* title, int width, int height); // on failure the reason is in SDL_GetError()
void WindowClose(void);
void WindowSize(int* width, int* height);
void WindowPresent(void);
SDL_Renderer* WindowRenderer(void);
