#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>

bool TextInit(void);  // after the window is open; on failure the reason is in SDL_GetError()
void TextQuit(void);  // before the window closes
void TextFlush(void); // forgets the cached text, after the renderer lost its textures
// `align` puts the left end (0), the middle (0.5) or the right end (1) of the text at x; y is its middle.
void TextDraw(const char* text, float size, float x, float y, float align, SDL_Color color);
float TextWidth(const char* text, float size);
