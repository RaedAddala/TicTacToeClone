#pragma once
#include <SDL.h>
#include "core/App.h"
#include "ui/Layout.h"

bool InputHandle(App* app, const Layout* layout, const SDL_Event* event); // true when the screen changed
