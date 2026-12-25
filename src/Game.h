#pragma once
#include <stdbool.h>

#define BOARD_SIZE 3
#define CELL_COUNT (BOARD_SIZE * BOARD_SIZE)

typedef enum
{
	PLAYER_NONE,
	PLAYER_X,
	PLAYER_O
} Player;

typedef enum
{
	STATE_PLAYING,
	STATE_WON,
	STATE_TIE
} GameState;

typedef struct
{
	Player board[CELL_COUNT];
	Player turn;
	Player winner;
	GameState state;
	int moves;
	unsigned win_cells; // bit i: cell i is on a winning line
} Game;

void GameInit(Game* game, Player first);
bool GamePlay(Game* game, int cell);
