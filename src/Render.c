#include <math.h>
#include "Render.h"
#include "SDL2_gfxPrimitives.h"

SDL_Window* Window = NULL;
SDL_Renderer* Renderer = NULL;
SDL_Texture* Canvas = NULL;

const int WINDOW_WIDTH = W_WIDTH;
const int WINDOW_HEIGHT = W_HEIGHT;
const float CELL_WIDTH = (float)W_WIDTH / N;
const float CELL_HEIGHT = (float)W_HEIGHT / N;

static void RenderRunningGame(int);
static void RenderGameOver(const SDL_Color*);
static void RenderGrid(const SDL_Color*);
static void RenderBoard(const SDL_Color*, const SDL_Color*);
static void RenderO(const SDL_Color*, Uint8 , Uint8);
static void RenderX(const SDL_Color*, Uint8 , Uint8);

const SDL_Color PLAYER_X_Color = { .r = 255,.g = 10,.b = 10 };
const SDL_Color PLAYER_O_Color = { .r = 10,.g = 10,.b = 255 };
const SDL_Color GHOST_X_Color = { .r = 95,.g = 4,.b = 4 };
const SDL_Color GHOST_O_Color = { .r = 4,.g = 4,.b = 95 };
const SDL_Color TIE_Color = { .r = 78,.g = 70,.b = 75 }; // I used paint to get the rgb of a grey color
const SDL_Color GRID_LINES_Color = { .r = 255,.g = 255,.b = 255 };


void Render(int hoverCell)
{
	SDL_SetRenderDrawColor(Renderer, 0, 0, 0, 255);
	SDL_RenderClear(Renderer);
	SDL_SetRenderTarget(Renderer, Canvas);
	SDL_RenderClear(Renderer);
	switch (Game.state)
	{
		case ONGAME:	 RenderRunningGame(hoverCell);	  break;
		case PLAYER_O_W: RenderGameOver(&PLAYER_O_Color); break;
		case PLAYER_X_W: RenderGameOver(&PLAYER_X_Color); break;
		case TIE:		 RenderGameOver(&TIE_Color);	  break;
	}
	SDL_SetRenderTarget(Renderer, NULL);
	SDL_RenderCopy(Renderer, Canvas, NULL, NULL);
	SDL_RenderPresent(Renderer);
}

void RenderRunningGame(int hoverCell)
{
	RenderGrid(&GRID_LINES_Color);
	if (hoverCell >= 0 && Game.board[hoverCell] == EMPTY)
	{
		const Uint8 r = (Uint8)(hoverCell / N), c = (Uint8)(hoverCell % N);
		if (Game.player == PLAYER_O) RenderO(&GHOST_O_Color, r, c);
		else RenderX(&GHOST_X_Color, r, c);
	}
	RenderBoard(&PLAYER_O_Color, &PLAYER_X_Color);
}
void RenderGameOver(const SDL_Color* color)
{
	RenderGrid(color);
	RenderBoard(color,color);
}

void RenderGrid(const SDL_Color* color)
{
	SDL_SetRenderDrawColor(Renderer, color->r, color->g, color->b, 255);
	int x,y;
	for (Uint8 i = 1; i < N; ++i)
	{
		x = (int)(CELL_WIDTH  * i);
		y = (int)(CELL_HEIGHT * i);
		SDL_RenderDrawLine(Renderer, x  , 0, x  , WINDOW_HEIGHT);
		SDL_RenderDrawLine(Renderer, x-1, 0, x-1, WINDOW_HEIGHT);
		SDL_RenderDrawLine(Renderer, x+1, 0, x+1, WINDOW_HEIGHT);

		SDL_RenderDrawLine(Renderer, 0, y  , WINDOW_WIDTH, y  );
		SDL_RenderDrawLine(Renderer, 0, y-1, WINDOW_WIDTH, y-1);
		SDL_RenderDrawLine(Renderer, 0, y+1, WINDOW_WIDTH, y+1);

	}
}
void RenderBoard(const SDL_Color* colorO, const SDL_Color* colorX)
{
	for (Uint8 i = 0; i < N; ++i)
	{
		for (Uint8 j = 0; j < N; ++j)
		{
			switch (Game.board[i * N + j])
			{
			case PLAYER_O: RenderO(colorO,i,j); break;
			case PLAYER_X: RenderX(colorX,i,j); break;
			default: ;
			}
		}
	}
}
void RenderO(const SDL_Color* colorO,Uint8 r,Uint8 c)
{
	const float half_box_side = fminf(CELL_WIDTH, CELL_HEIGHT) * 0.25f;
	const Sint16 centerX = (Sint16)(CELL_WIDTH * (c + 0.5f));
	const Sint16 centerY = (Sint16)(CELL_HEIGHT * (r + 0.5f));
	filledCircleRGBA(Renderer,centerX,centerY,(Sint16)(half_box_side + 7), colorO->r,colorO->g,colorO->b,255);
	filledCircleRGBA(Renderer,centerX,centerY,(Sint16)(half_box_side - 7), 0, 0, 0, 255);
}
void RenderX(const SDL_Color* colorX, Uint8 r, Uint8 c)
{
	const float half_box_side = fminf(CELL_WIDTH, CELL_HEIGHT) * 0.25f;
	const float centerX = CELL_WIDTH *(c + 0.5f);
	const float centerY = CELL_HEIGHT *(r + 0.5f);
	const Sint16 left = (Sint16)(centerX - half_box_side), right = (Sint16)(centerX + half_box_side);
	const Sint16 top = (Sint16)(centerY - half_box_side), bottom = (Sint16)(centerY + half_box_side);
	thickLineRGBA(Renderer, left, top, right, bottom, 12, colorX->r,colorX->g,colorX->b, 255);
	thickLineRGBA(Renderer, right, top, left, bottom, 12, colorX->r, colorX->g, colorX->b, 255);
}
