//
// Created by rafael on 12/2/26.
//

#include <stdio.h>

#include "../includes/minigame.h"

void	show_error(const char *message, const size_t len)
{
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", message, nullptr);
	write(2, message, len);
}

int	main()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		show_error("Error initializing SDL", strlen("Error initializing SDL"));
		return (1);
	}
	t_SDL_state	state = {0};
	if (!initialize_state(&state))
	{
		clean_state(&state);
		return (1);
	}
	t_assets	assets = {0};
	if (!initialize_assets(&assets, &state))
	{
		destroy_textures(&assets);
		clean_state(&state);
		return (1);
	}
	t_map	*maps = get_maps();
	if (!maps)
	{
		destroy_textures(&assets);
		clean_state(&state);
		return (1);
	}

	state.maps = maps;
	state.current_map = maps;
	bool	running = true;
	SDL_FRect	src = {.x = 0,.y = 0,.w = 32,.h = 32};
	t_player	player = {.x = (float)maps->player_x, .y = (float)maps->player_y};
	state.player = &player;

	while (running)
	{
		const uint64_t	now = SDL_GetTicksNS();
		state.delta_time = (double)(now - state.time) / 1000000000.0;
		state.time = now;
		SDL_PumpEvents();
		SDL_Event event = {0};
		while (SDL_PollEvent(&event))
		{
			running = process_events(&event);
			if (!running)
				break ;
		}
		update_player(&state);
		if (render(&assets, &state, &src))
		{
			destroy_textures(&assets);
			clean_state(&state);
			return (1);
		}
	}
	destroy_textures(&assets);
	clean_state(&state);
	free_maps(&maps, maps->n_maps);
}