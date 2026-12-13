//
// Created by rafael on 12/6/26.
//

#include <stdio.h>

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
		char buffer[1024] = {0};
		printf("%s\n", getcwd(buffer, 1024));
		show_error("Error loading enemy1\n", strlen("Error loading enemy1\n"));
		return (false);
	}
	SDL_SetTextureScaleMode(assets->enemy1, SDL_SCALEMODE_PIXELART);
	return (true);
}