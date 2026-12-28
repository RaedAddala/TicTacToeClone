#include "core/Options.h"
#include <SDL3/SDL.h>

static bool FindFile(char* path, size_t size)
{
	char* folder = SDL_GetPrefPath("Raed Addala", "TicTacToe");
	if (!folder) return false;
	SDL_snprintf(path, size, "%soptions.txt", folder);
	SDL_free(folder);
	return true;
}

// Reads one "name=number" line. A missing or impossible number leaves the default.
static int Read(const char* text, const char* name, int count, int normal)
{
	const char* line = SDL_strstr(text, name);
	const int value = line ? SDL_atoi(line + SDL_strlen(name)) : normal;
	return value >= 0 && value < count ? value : normal;
}

Options OptionsLoad(void)
{
	Options options = {.first_move = FIRST_ALTERNATE, .length = LENGTH_ENDLESS, .sound = true, .animations = true};
	char path[1024];
	char* text = FindFile(path, sizeof path) ? SDL_LoadFile(path, NULL) : NULL;
	if (!text) return options;
	options.first_move = (FirstMove)Read(text, "first_move=", FIRST_COUNT, (int)options.first_move);
	options.length = (MatchLength)Read(text, "match_length=", LENGTH_COUNT, (int)options.length);
	options.sound = Read(text, "sound=", 2, options.sound);
	options.animations = Read(text, "animations=", 2, options.animations);
	SDL_free(text);
	return options;
}

void OptionsSave(const Options* options)
{
	char path[1024], text[96];
	const int length = SDL_snprintf(text, sizeof text, "first_move=%d\nmatch_length=%d\nsound=%d\nanimations=%d\n",
	                                options->first_move, options->length, options->sound, options->animations);
	if (!FindFile(path, sizeof path) || !SDL_SaveFile(path, text, (size_t)length))
		SDL_Log("The options were not saved: %s", SDL_GetError());
}
