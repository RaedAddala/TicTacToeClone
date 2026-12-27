#include "draw/Window.h"

#define WINDOW_CHROME 64 // room left on a small display for the title bar

static SDL_Window* window;
static SDL_Renderer* renderer;

bool WindowOpen(const char* title, int width, int height)
{
	SDL_Rect usable;
	SDL_DisplayID display;
	float scale;
	if (!SDL_Init(SDL_INIT_VIDEO)) return false;
	display = SDL_GetPrimaryDisplay();
	scale = SDL_GetDisplayContentScale(display); // 0 when unknown
	if (scale <= 0) scale = 1;
	if (SDL_GetDisplayUsableBounds(display, &usable) && usable.h > WINDOW_CHROME && usable.w > 0)
	{
		scale = SDL_min(scale, (float)(usable.h - WINDOW_CHROME) / (float)height);
		scale = SDL_min(scale, (float)usable.w / (float)width);
	}
	window = SDL_CreateWindow(title, (int)((float)width * scale), (int)((float)height * scale),
	                          SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
	if (!window) return false;
	SDL_SetWindowMinimumSize(window, (int)((float)width * scale * 2 / 3), (int)((float)height * scale * 2 / 3));
	renderer = SDL_CreateRenderer(window, NULL);
	if (renderer) SDL_SetRenderVSync(renderer, 1);
	return renderer && SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
}

void WindowSize(int* width, int* height)
{
	SDL_GetCurrentRenderOutputSize(renderer, width, height);
}

void WindowToPixels(SDL_Event* event)
{
	SDL_ConvertEventToRenderCoordinates(renderer, event);
}

void WindowPresent(void)
{
	SDL_RenderPresent(renderer);
}

void WindowClose(void)
{
	if (renderer) SDL_DestroyRenderer(renderer);
	if (window) SDL_DestroyWindow(window);
	SDL_Quit();
}

SDL_Renderer* WindowRenderer(void)
{
	return renderer;
}
