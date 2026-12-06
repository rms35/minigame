//
// Created by rafael on 12/2/26.
//

#include "../includes/minigame.h"

int	main()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"initializing SDL·", nullptr);
		return (1);
	}
	t_SDLstate	state;
	if (initialze_state(&state))
		return (1);
	t_assets	assets = {0};
	if (initialze_assets(&assets, &state))
		return (1);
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
			SDL_RenderTexture(state.renderer, assets.enemy1, nullptr, nullptr);
			SDL_RenderPresent(state.renderer);
		}
	}
	clean_state(&state);
	destroy_textures(&assets);
}