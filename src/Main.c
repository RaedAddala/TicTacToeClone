/*
    Creator : Raed Addala
    Project : a TicTacToe clone
    Brief Description :
        This is my first programming project.
        I am making a TicTacToe Clone. No need for further info.
*/

#include <SDL.h>
#include <stdlib.h>
#include "Game.h"
#include "Input.h"
#include "Render.h"

static bool Run(void)
{
	Game game;
	Input input;
	bool dirty = true;
	if (!RenderInit()) return false;
	InputInit(&input, &game);
	RenderTitle(&game);
	for (;;)
	{
		SDL_Event event;
		if (dirty && !Render(&game, input.cursor)) return false;
		dirty = false;
		if (!SDL_WaitEvent(&event)) return false;
		do
		{
			if (RenderHandleEvent(&event)) dirty = true;
			switch (InputHandle(&input, &game, &event))
			{
			case INPUT_QUIT: return true;
			case INPUT_GAME_CHANGED:
				RenderTitle(&game);
				dirty = true;
				break;
			case INPUT_CURSOR_MOVED: dirty = true; break;
			case INPUT_NONE: break;
			}
		} while (SDL_PollEvent(&event));
	}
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
	RenderQuit();
	return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
