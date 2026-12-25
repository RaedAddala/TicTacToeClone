#include "Game.h"

#define LINE_COUNT 8

_Static_assert(BOARD_SIZE == 3, "LINES lists the lines of a 3x3 board");
static const int LINES[LINE_COUNT][BOARD_SIZE] = {
	{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6},
};

static unsigned WinningCells(const Player* board, Player player)
{
	unsigned cells = 0;
	for (int i = 0; i < LINE_COUNT; i++)
	{
		const int* line = LINES[i];
		if (board[line[0]] == player && board[line[1]] == player && board[line[2]] == player)
			cells |= 1u << line[0] | 1u << line[1] | 1u << line[2];
	}
	return cells;
}

void GameInit(Game* game, Player first)
{
	*game = (Game){.turn = first};
}

bool GamePlay(Game* game, int cell)
{
	if (game->state != STATE_PLAYING) return false;
	if (cell < 0 || cell >= CELL_COUNT) return false;
	if (game->board[cell] != PLAYER_NONE) return false;

	game->board[cell] = game->turn;
	game->moves++;
	game->win_cells = WinningCells(game->board, game->turn);
	if (game->win_cells)
	{
		game->state = STATE_WON;
		game->winner = game->turn;
	}
	else if (game->moves == CELL_COUNT)
		game->state = STATE_TIE;
	else
		game->turn = game->turn == PLAYER_X ? PLAYER_O : PLAYER_X;
	return true;
}
