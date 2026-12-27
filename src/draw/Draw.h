#pragma once
#include <SDL3/SDL.h>

SDL_Color DrawMix(SDL_Color from, SDL_Color to, float amount);
void DrawRect(SDL_FRect rect, SDL_Color color);
// The shapes below have smooth edges, and a halo `glow` pixels wide when glow is not 0.
void DrawCapsule(float ax, float ay, float bx, float by, float radius, SDL_Color color, float glow);
// A rectangle with its top-left and bottom-right corners cut off.
void DrawPlate(SDL_FRect rect, float cut, SDL_Color color, float glow);
// A ring, or the part of it that `sweep` (0 to 1) covers clockwise from the top.
void DrawArc(float cx, float cy, float radius, float thickness, float sweep, SDL_Color color, float glow);
