
#include "../includes/minigame.h"

bool	render(const t_assets *assets, const t_SDLstate *state)
{
	if (!SDL_SetRenderDrawColor(state->renderer, 20, 30, 30, 255))
		return (true);
	if (!SDL_RenderClear(state->renderer))
		return (true);
	if (!SDL_RenderTexture(state->renderer, assets->enemy1, nullptr, nullptr))
		return (true);
	if (!SDL_RenderPresent(state->renderer))
		return (true);
	return (false);
}