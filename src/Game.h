#pragma once
#include <SDL.h>

#define N 3

// game_t states 
#define ONGAME 0
#define PLAYER_O_W 1
#define PLAYER_X_W 2
#define TIE 3
// Player and board states :
#define EMPTY 0
#define PLAYER_O 1
#define PLAYER_X 2

typedef struct game_t
{
	Uint8 board[N * N];
	Uint8 player;
	Uint8 state;
} game_t;

// Defined in Game.c
extern game_t Game;
void InitGame(void);
void ClickOnCell(int row, int col);
