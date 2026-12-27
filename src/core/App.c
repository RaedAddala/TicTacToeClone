#include "core/App.h"

#define MAX_TICK_MS 32

static void Start(App* app, Uint64* at, int duration)
{
	*at = app->now;
	if (app->options.animations) app->busy_until = SDL_max(app->busy_until, app->now + (Uint64)duration);
}

static void ShowScreen(App* app, Screen screen)
{
	app->screen = screen;
	app->focus = WIDGET_NONE;
	app->pressed = WIDGET_NONE;
	Start(app, &app->screen_at, SCREEN_MS);
}

static void NewRound(App* app, Player starter)
{
	app->faded = app->game;
	app->starter = starter;
	app->pressed = WIDGET_NONE;
	GameInit(&app->game, starter);
	Start(app, &app->round_at, FADE_MS);
}

static Player NextStarter(const App* app, Player last)
{
	if (app->options.first_move == FIRST_ALTERNATE) return last == PLAYER_X ? PLAYER_O : PLAYER_X;
	return app->options.first_move == FIRST_O ? PLAYER_O : PLAYER_X;
}

static void NewMatch(App* app, Player last_starter)
{
	SDL_zero(app->score);
	app->match = true;
	NewRound(app, NextStarter(app, last_starter));
}

static void Restart(App* app)
{
	if (AppMatchOver(app))
		NewMatch(app, app->starter);
	else
		NewRound(app, app->game.state == STATE_PLAYING ? app->starter : NextStarter(app, app->starter));
}

// Plays the cell, or starts a new round once the result has been on screen long enough.
static void PlayCell(App* app, int cell)
{
	Game* game = &app->game;
	if (game->state != STATE_PLAYING)
	{
		if (app->now - app->over_at >= RESTART_LOCK_MS) Restart(app);
		return;
	}
	if (!GamePlay(game, cell)) return;
	Start(app, &app->placed_at[cell], game->board[cell] == PLAYER_X ? MARK_X_MS : MARK_O_MS);
	app->cue = game->board[cell] == PLAYER_X ? CUE_X : CUE_O;
	if (game->state == STATE_PLAYING) return;
	app->cue = game->state == STATE_WON ? CUE_WIN : CUE_DRAW;
	app->score[game->winner]++;
	app->match = !AppMatchOver(app);
	Start(app, &app->over_at, WIN_DELAY_MS + BUMP_MS);
}

static void ChangeOption(App* app, Widget widget)
{
	Options* options = &app->options;
	switch (widget)
	{
	case WIDGET_FIRST_MOVE: options->first_move = (FirstMove)((options->first_move + 1) % FIRST_COUNT); break;
	case WIDGET_LENGTH: options->length = (MatchLength)((options->length + 1) % LENGTH_COUNT); break;
	case WIDGET_SOUND: options->sound = !options->sound; break;
	default: options->animations = !options->animations; break;
	}
	if (widget == WIDGET_SOUND) app->cue = CUE_X;
	OptionsSave(options);
}

void AppInit(App* app, Uint64 now)
{
	*app = (App){.options = OptionsLoad(), .mouse = {-1, -1}, .now = now, .ticked_at = now};
	GameInit(&app->game, PLAYER_X);
	ShowScreen(app, SCREEN_MENU);
}

void AppActivate(App* app, Widget widget)
{
	switch (widget)
	{
	case WIDGET_QUIT: app->quit = true; break;
	case WIDGET_PLAY:
		NewMatch(app, PLAYER_O);
		app->faded = app->game;
		app->cue = CUE_O;
		ShowScreen(app, SCREEN_GAME);
		break;
	case WIDGET_CONTINUE:
		app->cue = CUE_O;
		ShowScreen(app, SCREEN_GAME);
		break;
	case WIDGET_BACK: ShowScreen(app, SCREEN_MENU); break;
	case WIDGET_AGAIN: Restart(app); break;
	case WIDGET_FIRST_MOVE:
	case WIDGET_LENGTH:
	case WIDGET_SOUND:
	case WIDGET_ANIMATIONS: ChangeOption(app, widget); break;
	default: PlayCell(app, widget - WIDGET_CELL); break;
	}
}

Widget AppMenuTop(const App* app)
{
	return app->match ? WIDGET_CONTINUE : WIDGET_PLAY;
}

int AppWinsNeeded(const App* app)
{
	static const int WINS[LENGTH_COUNT] = {[LENGTH_3] = 3, [LENGTH_5] = 5};
	return WINS[app->options.length];
}

bool AppMatchOver(const App* app)
{
	const int needed = AppWinsNeeded(app);
	return needed > 0 && app->game.state == STATE_WON && app->score[app->game.winner] >= needed;
}

bool AppTick(App* app, Uint64 now)
{
	const float step = app->options.animations ? (float)SDL_min(now - app->ticked_at, MAX_TICK_MS) / HOVER_MS : 1.0f;
	const bool playing = app->screen == SCREEN_GAME && app->game.state == STATE_PLAYING;
	bool moving = false;
	app->now = app->ticked_at = now;
	for (int i = 0; i < WIDGET_COUNT; i++)
	{
		const bool cell = i < WIDGET_CELL + CELL_COUNT;
		const float target = i == (int)app->focus && (playing || !cell) ? 1.0f : 0.0f;
		float* heat = &app->heat[i];
		*heat = *heat < target ? SDL_min(*heat + step, target) : SDL_max(*heat - step, target);
		if (*heat != target) moving = true;
	}
	return app->options.animations && (moving || now < app->busy_until);
}

float AppProgress(const App* app, Uint64 since, int duration)
{
	if (!app->options.animations || app->now >= since + (Uint64)duration) return 1.0f;
	return app->now > since ? (float)(app->now - since) / (float)duration : 0.0f;
}
