//
// Created by rafael on 12/2/26.
//

#include "../includes/minigame.h"

#define WIDTH 1600
#define HEIGHT 1000

static void clean_state(const t_SDLstate *state)
{
	SDL_DestroyWindow(state->window);
	SDL_DestroyRenderer(state->renderer);
	SDL_Quit();
}

int	main()
{
	t_SDLstate	state;

	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"initializing SDL·", nullptr);
		return (1);
	}
	state.flags = SDL_WINDOW_RESIZABLE;
	state.window = SDL_CreateWindow("Minigame", WIDTH, HEIGHT, state.flags);
	if (!state.window)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating window", nullptr);
		clean_state(&state);
		write(2, "Error creating window", 21);
		return (1);
	}
	state.renderer = SDL_CreateRenderer(state.window, nullptr);
	if (!state.renderer)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"creating renderer", nullptr);
		clean_state(&state);
		write(2, "Error creating renderer", 23);
		return (1);
	}
	bool	running = true;
	while (running)
	{
		SDL_Event event = {0};
		while (SDL_PollEvent(&event))
		{
			SDL_PollEvent(&event);
			running = process_events(&event);
			if (!running)
				break ;
			SDL_SetRenderDrawColor(state.renderer, 255, 255, 255, 255);
			SDL_RenderClear(state.renderer);
			SDL_RenderPresent(state.renderer);
		}
	}
	clean_state(&state);
}