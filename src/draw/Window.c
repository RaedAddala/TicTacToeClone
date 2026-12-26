#include "draw/Window.h"

#define WINDOW_CHROME 64 // room left on a small display for the title bar

static SDL_Window* window;
static SDL_Renderer* renderer;

bool WindowOpen(const char* title, int width, int height)
{
	SDL_Rect display;
	int w = width, h = height;
	if (SDL_Init(SDL_INIT_VIDEO)) return false;
	if (SDL_GetDisplayUsableBounds(0, &display) == 0 && display.h - WINDOW_CHROME < h)
	{
		h = display.h - WINDOW_CHROME;
		w = h * width / height;
	}
	window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h,
	                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	if (!window) return false;
	SDL_SetWindowMinimumSize(window, width * 2 / 3, height * 2 / 3);
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
	return renderer && SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) == 0;
}

void WindowSize(int* width, int* height)
{
	SDL_GetRendererOutputSize(renderer, width, height);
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
