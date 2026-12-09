
#include  "../includes/minigame.h"

void clean_state(const t_SDL_state *state)
{
	SDL_DestroyWindow(state->window);
	SDL_DestroyRenderer(state->renderer);
	SDL_Quit();
}

bool	initialize_state(t_SDL_state *state)
{
	state->flags = SDL_WINDOW_RESIZABLE;
	state->window = SDL_CreateWindow("Minigame", WIDTH, HEIGHT, state->flags);
	if (!state->window)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating window", nullptr);
		write(2, "Error creating window", 21);
		return (true);
	}
	state->renderer = SDL_CreateRenderer(state->window, nullptr);
	if (!state->renderer)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating renderer", nullptr);
		write(2, "Error creating renderer", 23);
		return (true);
	}
	SDL_SetRenderLogicalPresentation(state->renderer, WIDTH, HEIGHT,
		SDL_LOGICAL_PRESENTATION_LETTERBOX);
	SDL_SetRenderVSync(state->renderer, 1);
	state->time = SDL_GetTicksNS();
	return (false);
}