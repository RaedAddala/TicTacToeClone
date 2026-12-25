/*
	Creator : Raed Addala
	Project : a TicTacToe clone
	Brief Description :
		This is my first programming project.
		I am making a TicTacToe Clone. No need for further info.
		Update : I made the rendering of the different game states.
		Update : Implemented the ClickOnCell function and the game logic is right
	Date of update : 30/03/2022
*/

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "Game.h"
#include "Render.h"

SDL_bool Init(void);
void Quit(void);

int main(int argc, char** argv)
{
	(void)argc; (void)argv; // SDL needs this exact signature for main
	atexit(Quit);
	if (Init() == SDL_FALSE) exit(EXIT_FAILURE);
	SDL_bool Working = SDL_TRUE;
	SDL_Event event;
	while (Working)
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_QUIT:
				Working = SDL_FALSE;
				goto EnDofLoop;
			case SDL_MOUSEBUTTONDOWN:
				ClickOnCell((int)SDL_floorf(event.button.y / CELL_HEIGHT), (int)SDL_floorf(event.button.x / CELL_WIDTH));
				break;
			default:
				break;
			}
		}
		Render();
	EnDofLoop:;
	}
	exit(EXIT_SUCCESS);
}
SDL_bool Init(void)
{
	if (SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("%s", SDL_GetError());
		return SDL_FALSE;
	}
	Window = SDL_CreateWindow("TicTacToe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

	if (!Window)
	{
		SDL_Log("%s", SDL_GetError());
		return SDL_FALSE;
	}
	Renderer = SDL_CreateRenderer(Window, -1, SDL_RENDERER_PRESENTVSYNC);
	if (!Renderer)
	{
		SDL_Log("%s", SDL_GetError());
		return SDL_FALSE;
	}
	InitGame();
	return SDL_TRUE;
}
void Quit(void)
{
	if (Renderer) SDL_DestroyRenderer(Renderer);
	if (Window) SDL_DestroyWindow(Window);
	SDL_Quit();
}
