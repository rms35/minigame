//
// Created by rafael on 12/6/26.
//

#include  "../includes/minigame.h"

void	destroy_textures(const t_assets *assets)
{
	SDL_DestroyTexture(assets->enemy1);
}

bool	initialize_assets(t_assets *assets, const t_SDL_state *state)
{
	assets->enemy1 = IMG_LoadTexture(state->renderer, "assets/enemy/idle.png");
	if (!assets->enemy1)
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error "
				"loading enemy1", nullptr);
		clean_state(state);
		write(2, "Error loading enemy1", 20);
		return (true);
	}
	SDL_SetTextureScaleMode(assets->enemy1, SDL_SCALEMODE_PIXELART);
	return (false);
}