
#include <stdio.h>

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
		show_error("Error creating window\n", strlen("Error creating window\n"));
		return (false);
	}
	state->renderer = SDL_CreateRenderer(state->window, nullptr);
	if (!state->renderer)
	{
		show_error("Error creating renderer\n", strlen("Error  creating renderer\n"));
		return (false);
	}
	SDL_SetRenderLogicalPresentation(state->renderer, WIDTH, HEIGHT,
		SDL_LOGICAL_PRESENTATION_LETTERBOX);
	SDL_SetRenderVSync(state->renderer, 1);
	state->time = SDL_GetTicksNS();
	state->window_width = WIDTH;
	state->window_height = HEIGHT;
	state->KB_state = SDL_GetKeyboardState(nullptr);
	state->base_dir = SDL_GetBasePath();
	if (!state->base_dir)
	{
		show_error("Error creating directory\n", strlen("Error creating directory\n"));
		return (false);
	}
	if (chdir(state->base_dir) != 0 || chdir("..") != 0)
	{
		show_error("Error setting working directory\n",
				strlen("Error setting working directory\n"));
		return (false);
	}
	return (true);
}