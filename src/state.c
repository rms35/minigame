#include  "../includes/minigame.h"

void clean_state(const t_SDLstate *state)
{
	SDL_DestroyWindow(state->window);
	SDL_DestroyRenderer(state->renderer);
	SDL_Quit();
}

bool	initialze_state(t_SDLstate *state)
{
	state->flags = SDL_WINDOW_RESIZABLE;
	state->window = SDL_CreateWindow("Minigame", WIDTH, HEIGHT, state->flags);
	if (!state->window)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating window", nullptr);
		clean_state(state);
		write(2, "Error creating window", 21);
		return (true);
	}
	state->renderer = SDL_CreateRenderer(state->window, nullptr);
	if (!state->renderer)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating renderer", nullptr);
		clean_state(state);
		write(2, "Error creating renderer", 23);
		return (true);
	}
	return (false);
}