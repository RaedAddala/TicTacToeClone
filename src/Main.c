/*
    Creator : Raed Addala
    Project : a TicTacToe clone
    Brief Description :
        This is my first programming project.
        I am making a TicTacToe Clone. No need for further info.
*/

#include <SDL.h>
#include <stdlib.h>
#include "core/App.h"
#include "draw/Text.h"
#include "draw/Window.h"
#include "screens/Render.h"
#include "ui/Input.h"
#include "ui/Layout.h"

#define FRAME_MS 16 // paces the animations when the renderer does not wait for the display

// Sleeps until the next event, except while an animation runs: then it draws a frame at a time.
static bool Run(void)
{
	App app;
	Layout layout;
	bool dirty = true, animating = false;
	if (!WindowOpen("TicTacToe", DESIGN_WIDTH, DESIGN_HEIGHT) || !TextInit()) return false;
	AppInit(&app, SDL_GetTicks64());
	while (!app.quit)
	{
		SDL_Event event;
		const bool settling = animating; // the frame after the last one shows everything at rest
		int timeout = -1, width = DESIGN_WIDTH, height = DESIGN_HEIGHT;
		animating = AppTick(&app, SDL_GetTicks64());
		if (dirty || animating || settling)
		{
			WindowSize(&width, &height);
			LayoutCompute(&layout, width, height);
			Render(&app, &layout);
			dirty = false;
		}
		if (animating)
		{
			const Uint64 next = app.now + FRAME_MS, now = SDL_GetTicks64();
			timeout = next > now ? (int)(next - now) : 0;
		}
		if (!SDL_WaitEventTimeout(&event, timeout))
		{
			if (animating) continue;
			return false;
		}
		app.now = SDL_GetTicks64();
		do
		{
			if (event.type == SDL_RENDER_DEVICE_RESET) TextFlush();
			if (event.type == SDL_WINDOWEVENT || event.type == SDL_RENDER_TARGETS_RESET ||
			    event.type == SDL_RENDER_DEVICE_RESET || InputHandle(&app, &layout, &event))
				dirty = true;
		} while (SDL_PollEvent(&event));
	}
	return true;
}

int main(int argc, char** argv)
{
	(void)argc, (void)argv; // SDL needs this exact signature for main
	const bool ok = Run();
	if (!ok)
	{
		char message[256]; // a copy: showing the box reuses SDL's error buffer
		SDL_strlcpy(message, SDL_GetError(), sizeof message);
		SDL_Log("%s", message);
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "TicTacToe", message, NULL);
	}
	TextQuit();
	WindowClose();
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
