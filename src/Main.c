/*
    Creator : Raed Addala
    Project : a TicTacToe clone
    Brief Description :
        This is my first programming project.
        I am making a TicTacToe Clone. No need for further info.
*/

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>
#include "core/App.h"
#include "draw/Text.h"
#include "draw/Window.h"
#include "screens/Render.h"
#include "sound/Sound.h"
#include "ui/Input.h"
#include "ui/Layout.h"

#define FRAME_MS 16      // paces the animations when the renderer does not wait for the display
#define SILENCE_MS 30000 // without an event, before the sound is closed

static App app;
static Layout layout;

static void Draw(void)
{
	int width = DESIGN_WIDTH, height = DESIGN_HEIGHT;
	WindowSize(&width, &height);
	LayoutCompute(&layout, &app, width, height);
	Render(&app, &layout);
}

// Windows and macOS hold up the loop while the window is being resized, so those frames are drawn from here.
static bool SDLCALL DrawResizing(void* data, SDL_Event* event)
{
	(void)data;
	if (event->type == SDL_EVENT_WINDOW_EXPOSED && event->window.data1)
	{
		AppTick(&app, SDL_GetTicks());
		Draw();
	}
	return true;
}

// Sleeps until the next event, except while an animation runs: then it draws a frame at a time.
static bool Run(void)
{
	bool dirty = true, animating = false;
	if (!WindowOpen("TicTacToe", DESIGN_WIDTH, DESIGN_HEIGHT) || !TextInit()) return false;
	AppInit(&app, SDL_GetTicks());
	if (!SDL_AddEventWatch(DrawResizing, NULL)) return false;
	while (!app.quit)
	{
		SDL_Event event;
		const bool settling = animating; // the frame after the last one shows everything at rest
		int timeout = -1;
		animating = AppTick(&app, SDL_GetTicks());
		if (dirty || animating || settling)
		{
			Draw();
			dirty = false;
		}
		if (animating)
		{
			const Uint64 next = app.now + FRAME_MS, now = SDL_GetTicks();
			timeout = next > now ? (int)(next - now) : 0;
		}
		else if (SoundIsOpen())
			timeout = SILENCE_MS;
		if (!SDL_WaitEventTimeout(&event, timeout))
		{
			if (timeout < 0) return false;
			if (!animating) SoundClose();
			continue;
		}
		app.now = SDL_GetTicks();
		do
		{
			WindowToPixels(&event);
			if (event.type == SDL_EVENT_RENDER_DEVICE_RESET) TextFlush();
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_F11 && !event.key.repeat)
				WindowToggleFullscreen();
			if ((event.type >= SDL_EVENT_WINDOW_FIRST && event.type <= SDL_EVENT_WINDOW_LAST) ||
			    event.type == SDL_EVENT_RENDER_TARGETS_RESET || event.type == SDL_EVENT_RENDER_DEVICE_RESET ||
			    InputHandle(&app, &layout, &event))
				dirty = true;
		} while (SDL_PollEvent(&event));
		if (app.cue != CUE_NONE && app.options.sound) SoundPlay(app.cue);
		app.cue = CUE_NONE;
	}
	return true;
}

int main(int argc, char** argv)
{
	(void)argc, (void)argv; // SDL needs this exact signature for main
	SDL_SetAppMetadata("TicTacToe", APP_VERSION, APP_ID);
	const bool ok = Run();
	if (!ok)
	{
		char message[256]; // a copy: showing the box reuses SDL's error buffer
		SDL_strlcpy(message, SDL_GetError(), sizeof message);
		SDL_Log("%s", message);
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "TicTacToe", message, NULL);
	}
	SDL_RemoveEventWatch(DrawResizing, NULL);
	SoundClose();
	TextQuit();
	WindowClose();
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
