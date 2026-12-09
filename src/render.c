
#include <stdio.h>

#include "../includes/minigame.h"

static bool	render_enemy(const t_assets *assets, t_SDL_state *state,
	SDL_FRect *src)
{
	static uint64_t	accumulator;

	if (!SDL_RenderTexture(state->renderer, assets->enemy1, src, nullptr))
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

bool	render(const t_assets *assets, t_SDL_state *state, SDL_FRect *src)
{
	if (!SDL_SetRenderDrawColor(state->renderer, 20, 10, 30, 255))
		return (true);
	if (!SDL_RenderClear(state->renderer))
		return (true);
	if (render_enemy(assets, state, src))
		return (true);
	if (!SDL_RenderPresent(state->renderer))
		return (true);
	return (false);
}