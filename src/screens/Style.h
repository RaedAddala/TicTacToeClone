#pragma once
#include <SDL3/SDL.h>
#include "core/Game.h"

// Fractions of a mark's box.
#define MARK_WEIGHT 0.10f
#define ICON_WEIGHT 0.13f
#define MARK_GLOW 0.07f
#define CORE 0.3f // width of the bright middle of a neon tube, as a fraction of the tube

#define DIMMED 0.22f
#define TIED 0.45f
#define GHOST 0.3f
#define WIN_BAR_REACH 0.15f // how far the bar passes the outer cell centres, as a fraction of their distance
#define GRID_STEP 40
#define SCANLINE_STEP 4

static const SDL_Color GROUND = {0x0B, 0x0A, 0x1A, 255};
static const SDL_Color SURFACE = {0x15, 0x13, 0x3A, 255};
static const SDL_Color EDGE = {0x34, 0x30, 0x7A, 255};
static const SDL_Color GRID = {0x55, 0x46, 0xD6, 255};
static const SDL_Color KEYCAP = {0x4B, 0x47, 0x99, 255};
static const SDL_Color TEXT = {0xEA, 0xF0, 0xFF, 255};
static const SDL_Color MUTED = {0x9A, 0xA1, 0xCF, 255};
static const SDL_Color AMBER = {0xFF, 0xD2, 0x3F, 255};
static const SDL_Color AMBER_EDGE = {0x7A, 0x5F, 0x00, 255};
static const SDL_Color AMBER_INK = {0x4A, 0x3A, 0x00, 255};
static const SDL_Color WHITE = {255, 255, 255, 255};
static const SDL_Color SCANLINE = {0, 0, 0, 48};
static const SDL_Color MARK[] = {[PLAYER_X] = {0xFF, 0x3D, 0x8B, 255}, [PLAYER_O] = {0x22, 0xE3, 0xF2, 255}};

static inline float Ease(float t)
{
	const float rest = 1 - t;
	return 1 - rest * rest * rest;
}

static inline SDL_FRect Inflate(SDL_FRect rect, float by)
{
	return (SDL_FRect){rect.x - by, rect.y - by, rect.w + 2 * by, rect.h + 2 * by};
}
