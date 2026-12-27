#pragma once
#include <stdbool.h>

typedef enum
{
	FIRST_X,
	FIRST_O,
	FIRST_ALTERNATE,
	FIRST_COUNT
} FirstMove;

typedef enum
{
	LENGTH_ENDLESS,
	LENGTH_3,
	LENGTH_5,
	LENGTH_COUNT
} MatchLength;

// The choices of the menu. They are kept between two runs of the game.
typedef struct
{
	FirstMove first_move;
	MatchLength length;
	bool sound;
	bool animations;
} Options;

Options OptionsLoad(void);
void OptionsSave(const Options* options);
