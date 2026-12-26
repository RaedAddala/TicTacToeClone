#pragma once
#include "core/App.h"
#include "ui/Layout.h"

// The parts both screens are built from.
void PaintPanel(SDL_FRect rect, float cut, SDL_Color fill, SDL_Color border, float thickness, float glow);
float PaintLift(const App* app, Widget widget);
SDL_Color PaintOutline(const App* app, Widget widget, SDL_Color normal);
void PaintMark(Player mark, SDL_FRect box, float weight, float progress, SDL_Color ground, float strength, bool lit);
float PaintKeycapWidth(const Layout* layout, const char* key);
void PaintKeycap(const Layout* layout, const char* key, float x, float y, SDL_Color fill, bool on_amber);
void PaintButton(const App* app, const Layout* layout, Widget widget, const char* label, const char* key, bool primary);
