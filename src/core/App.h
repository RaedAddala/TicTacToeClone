#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>
#include "core/Game.h"
#include "core/Options.h"

#define MARK_X_MS 180
#define MARK_O_MS 200
#define HOVER_MS 80
#define WIN_DELAY_MS 150 // the winning mark is drawn before the result shows
#define WIN_MS 250
#define DIM_MS 200
#define BUMP_MS 320
#define FADE_MS 150
#define SCREEN_MS 180
#define RESTART_LOCK_MS 400

typedef enum
{
	SCREEN_MENU,
	SCREEN_GAME
} Screen;

typedef enum
{
	CUE_NONE,
	CUE_X,
	CUE_O,
	CUE_WIN,
	CUE_DRAW
} Cue;

typedef enum
{
	WIDGET_NONE = -1,
	WIDGET_CELL, // the cells are WIDGET_CELL + 0 .. CELL_COUNT - 1
	WIDGET_BACK = WIDGET_CELL + CELL_COUNT,
	WIDGET_AGAIN,
	WIDGET_CONTINUE, // the menu, from top to bottom; this one shows only once a match has started
	WIDGET_PLAY,
	WIDGET_FIRST_MOVE, // the options
	WIDGET_LENGTH,
	WIDGET_SOUND,
	WIDGET_ANIMATIONS,
	WIDGET_QUIT,
	WIDGET_COUNT
} Widget;

typedef struct
{
	Screen screen;
	bool quit;
	Options options;
	Cue cue;    // the sound to play next
	bool match; // one is under way, so the menu can go back to it
	Game game;
	Game faded; // the round before, while its marks fade out
	Player starter;
	int score[3];     // indexed by Player; PLAYER_NONE counts the draws
	Widget focus;     // under the mouse, or chosen with the arrow keys
	bool keyboard;    // the arrow keys chose it, so it is outlined
	Widget pressed;   // where the left button went down
	SDL_FPoint mouse; // {-1, -1} outside the window
	Uint64 now, ticked_at, busy_until;
	Uint64 screen_at, round_at, over_at, placed_at[CELL_COUNT];
	float heat[WIDGET_COUNT]; // 0 to 1: how far each highlight has faded in
} App;

void AppInit(App* app, Uint64 now);
void AppActivate(App* app, Widget widget);
Widget AppMenuTop(const App* app);
int AppWinsNeeded(const App* app); // to win the match; 0 when it is endless
bool AppMatchOver(const App* app);
bool AppTick(App* app, Uint64 now); // true while an animation is running
float AppProgress(const App* app, Uint64 since, int duration);
