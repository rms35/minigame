
#include <stdio.h>

#include "../includes/minigame.h"

static bool	render_enemy(const t_assets *assets, const t_SDL_state *state,
	SDL_FRect *src)
{
	static uint64_t	accumulator;
	const SDL_FRect	dst = {.x = WIDTH / 2 - 16,.y = HEIGHT / 2 - 16,.w = 32,.h =
		32};

	if (!SDL_RenderTexture(state->renderer, assets->player_idle, src, &dst))
		return (true);
	const uint64_t	now = SDL_GetTicksNS();
	if (accumulator == 0 || now - accumulator > 120000000)
	{
		accumulator = now;
		if (src->x < src->w * 7 - 0.1 || src->x > src->w * 7 + 0.1)
			src->x = src->x + src->w;
		else
			src->x = 0;
	}
	return (false);
}

bool    render(const t_assets *assets, const t_SDL_state *state, SDL_FRect *src)
{
	bool                    ret = false;
	const SDL_FRect game_area = {0, 0, WIDTH, HEIGHT};

	if (!SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255))
		ret = true;
	if (!SDL_RenderClear(state->renderer))
		ret = true;
	if (!SDL_SetRenderDrawColor(state->renderer, 20, 10, 30, 255))
		ret = true;
	if (!SDL_RenderFillRect(state->renderer, &game_area))
		ret = true;
	if (render_enemy(assets, state, src))
		ret = true;
	if (!SDL_RenderPresent(state->renderer))
		ret = true;
	return (ret);
}