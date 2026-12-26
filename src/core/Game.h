#pragma once
#include <stdbool.h>

#define BOARD_SIZE 3
#define CELL_COUNT (BOARD_SIZE * BOARD_SIZE)
#define LINE_COUNT 8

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
	unsigned win_lines; // bit i: LINES[i] is a winning line
} Game;

extern const int LINES[LINE_COUNT][BOARD_SIZE];

void GameInit(Game* game, Player first);
bool GamePlay(Game* game, int cell);
