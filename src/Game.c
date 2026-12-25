#include "Game.h"

game_t Game;

static SDL_bool EmptyCellsCheck(void);
static SDL_bool PlayerWonConditionCheck(Uint8);

void ClickOnCell(int row, int col)
{
	if (row < 0 || row >= N || col < 0 || col >= N) return; // click outside the board
	if (Game.state == ONGAME)
	{
		if (Game.board[row * N + col] == EMPTY)
		{
			Game.board[row * N + col] = Game.player;

			if (Game.player == PLAYER_O) Game.player = PLAYER_X;
			else Game.player = PLAYER_O;
			// CHECK GAME OVER STATES CONDITIONS :
			if (PlayerWonConditionCheck(PLAYER_O) == SDL_TRUE)
				Game.state = PLAYER_O_W;
			else if (PlayerWonConditionCheck(PLAYER_X) == SDL_TRUE)
				Game.state = PLAYER_X_W;
			else if (EmptyCellsCheck() == SDL_TRUE) Game.state = TIE;
		}
	}
	else InitGame();
}
void InitGame(void)
{
	for (register Uint8 i = 0; i < N * N; i++)
		Game.board[i] = EMPTY;
	Game.player = PLAYER_X;
	Game.state = ONGAME;
}

static SDL_bool PlayerWonConditionCheck(Uint8 player)
{

	Uint8 solidCol, solidRow, DiagL, DiagR = DiagL = 0;

	for (Uint8 i = 0; i < N; ++i)
	{
		solidCol = solidRow = 0;
		for (Uint8 j = 0; j < N; ++j)
		{
			if (Game.board[i * N + j] == player) ++solidRow;
			if (Game.board[j * N + i] == player) ++solidCol;
		}
		if (solidRow >= N || solidCol >= N)return SDL_TRUE;
		if (Game.board[i * N + i] == player) ++DiagL;
		if (Game.board[i * N + (N - i - 1)] == player) ++DiagR;
	}
	if (DiagR >= N || DiagL >= N)return SDL_TRUE;
	return SDL_FALSE;
}
static SDL_bool EmptyCellsCheck(void)
{
	for (register Uint8 i = 0; i < N * N; i++)
		if (Game.board[i] == EMPTY)	return SDL_FALSE;
	return SDL_TRUE;
}
