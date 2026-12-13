//
// Created by rafael on 12/6/26.
//

#include <stdio.h>

#include  "../includes/minigame.h"

void	destroy_textures(const t_assets *assets)
{
	SDL_DestroyTexture(assets->player_idle);
}

bool	initialize_assets(t_assets *assets, const t_SDL_state *state)
{
	assets->player_idle = IMG_LoadTexture(state->renderer, "assets/enemy/idle.png");
	if (!assets->player_idle)
	{
		char buffer[1024] = {0};
		printf("%s\n", getcwd(buffer, 1024));
		show_error("Error loading player\n", strlen("Error loading player\n"));
		return (false);
	}
	SDL_SetTextureScaleMode(assets->player_idle, SDL_SCALEMODE_PIXELART);
	return (true);
}