/*
	Creator : Raed Addala
	Project : a TicTacToe clone
	Brief Description :
		This is my first programming project.
		I am making a TicTacToe Clone. No need for further info.
		Update : I made the rendering of the different game states.
		Update : Implemented the ClickOnCell function and the game logic is right
		Update : Reworked the input (left click on release, R restarts, Esc quits),
			added the hover mark and the turn in the window title, made the window resizable.
	Date of update : 25/12/2026
*/

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "Game.h"
#include "Render.h"

#define RESTART_LOCK_MS 400

SDL_bool Init(void);
void Quit(void);
static int CellAt(int x, int y);
static void UpdateTitle(void);

int main(int argc, char** argv)
{
	(void)argc; (void)argv; // SDL needs this exact signature for main
	atexit(Quit);
	if (Init() == SDL_FALSE) exit(EXIT_FAILURE);
	SDL_bool Working = SDL_TRUE;
	SDL_Event event;
	int Hover = -1, Pressed = -1;
	Uint32 GameOverAt = 0;
	while (Working)
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_QUIT:
				Working = SDL_FALSE;
				break;
			case SDL_KEYDOWN:
				if (event.key.keysym.sym == SDLK_ESCAPE) Working = SDL_FALSE;
				if (event.key.keysym.sym == SDLK_r) InitGame();
				break;
			case SDL_MOUSEMOTION:
				if (event.motion.which != SDL_TOUCH_MOUSEID) Hover = CellAt(event.motion.x, event.motion.y);
				break;
			case SDL_WINDOWEVENT:
				if (event.window.event == SDL_WINDOWEVENT_LEAVE) Hover = -1;
				break;
			case SDL_MOUSEBUTTONDOWN:
				if (event.button.button == SDL_BUTTON_LEFT) Pressed = CellAt(event.button.x, event.button.y);
				break;
			case SDL_MOUSEBUTTONUP:
				if (event.button.button != SDL_BUTTON_LEFT) break;
				if (Pressed >= 0 && Pressed == CellAt(event.button.x, event.button.y)
					&& (Game.state == ONGAME || event.button.timestamp - GameOverAt >= RESTART_LOCK_MS))
				{
					ClickOnCell(Pressed / N, Pressed % N);
					if (Game.state != ONGAME) GameOverAt = event.button.timestamp;
				}
				Pressed = -1;
				break;
			default:
				break;
			}
		}
		if (!Working) break;
		UpdateTitle();
		Render(Hover);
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
		WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

	if (!Window)
	{
		SDL_Log("%s", SDL_GetError());
		return SDL_FALSE;
	}
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	Renderer = SDL_CreateRenderer(Window, -1, SDL_RENDERER_PRESENTVSYNC);
	if (Renderer) Canvas = SDL_CreateTexture(Renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!Canvas || SDL_RenderSetLogicalSize(Renderer, WINDOW_WIDTH, WINDOW_HEIGHT))
	{
		SDL_Log("%s", SDL_GetError());
		return SDL_FALSE;
	}
	InitGame();
	return SDL_TRUE;
}
static int CellAt(int x, int y)
{
	if (x < 0 || x >= WINDOW_WIDTH || y < 0 || y >= WINDOW_HEIGHT) return -1;
	return (int)(y / CELL_HEIGHT) * N + (int)(x / CELL_WIDTH);
}
static void UpdateTitle(void)
{
	static const char* shown;
	const char* title;
	switch (Game.state)
	{
	case PLAYER_O_W: title = "TicTacToe - O wins, click or press R"; break;
	case PLAYER_X_W: title = "TicTacToe - X wins, click or press R"; break;
	case TIE:		 title = "TicTacToe - Tie, click or press R";	 break;
	default:		 title = Game.player == PLAYER_X ? "TicTacToe - X to play" : "TicTacToe - O to play";
	}
	if (title != shown) SDL_SetWindowTitle(Window, shown = title);
}
void Quit(void)
{
	if (Renderer) SDL_DestroyRenderer(Renderer);
	if (Window) SDL_DestroyWindow(Window);
	SDL_Quit();
}
