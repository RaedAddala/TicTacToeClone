#include "screens/Render.h"
#include "draw/Draw.h"
#include "draw/Window.h"
#include "screens/GameScreen.h"
#include "screens/MenuScreen.h"
#include "screens/Style.h"

void Render(const App* app, const Layout* layout)
{
	const SDL_FRect window = {0, 0, layout->width, layout->height};
	const float grid = GRID_STEP * layout->unit, scan = SDL_max(SDL_floorf(SCANLINE_STEP * layout->unit + 0.5f), 3.0f);
	const float arriving = 1 - Ease(AppProgress(app, app->screen_at, SCREEN_MS));

	DrawRect(window, GROUND);
	for (float x = SDL_fmodf(window.w / 2, grid); x < window.w; x += grid)
		DrawRect((SDL_FRect){SDL_floorf(x), 0, 1, window.h}, DrawMix(GROUND, GRID, 0.09f));
	for (float y = SDL_fmodf(window.h / 2, grid); y < window.h; y += grid)
		DrawRect((SDL_FRect){0, SDL_floorf(y), window.w, 1}, DrawMix(GROUND, GRID, 0.09f));
	if (app->screen == SCREEN_MENU)
		MenuScreenDraw(app, layout);
	else
		GameScreenDraw(app, layout);
	if (arriving > 0) DrawRect(window, (SDL_Color){GROUND.r, GROUND.g, GROUND.b, (Uint8)(255 * arriving)});
	for (float y = 0; y < window.h; y += scan)
		DrawRect((SDL_FRect){0, y, window.w, 1}, SCANLINE);
	WindowPresent();
}
