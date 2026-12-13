
#include "../includes/minigame.h"

static void	animate_player(SDL_FRect *src)
{
	static uint64_t	accumulator;

	const uint64_t	now = SDL_GetTicksNS();
	if (accumulator == 0 || now - accumulator > 120000000)
	{
		accumulator = now;
		if (src->x < src->w * 7 - 0.1 || src->x > src->w * 7 + 0.1)
			src->x = src->x + src->w;
		else
			src->x = 0;
	}
}

static bool	render_player(const t_assets *assets, const t_SDL_state *state,
	SDL_FRect *src)
{

	const SDL_FRect	dst = {.x = state->player->x - 16,.y = state->player->y -
		16,.w = PLAYER_SIZE,.h = PLAYER_SIZE};
	if (!SDL_RenderTextureRotated(state->renderer, assets->player_idle, src,
		&dst, 0, nullptr, state->player->flip))
		return (true);
	animate_player(src);
	return (false);
}

bool    render(const t_assets *assets, const t_SDL_state *state, SDL_FRect *src)
{
	bool			ret = false;
	const SDL_FRect	game_area = {.x = 0, .y = 0, .w = WIDTH, .h = HEIGHT};

	if (!SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255))
		ret = true;
	if (!SDL_RenderClear(state->renderer))
		ret = true;
	if (!SDL_SetRenderDrawColor(state->renderer, 20, 10, 30, 255))
		ret = true;
	if (!SDL_RenderFillRect(state->renderer, &game_area))
		ret = true;
	if (render_player(assets, state, src))
		ret = true;
	if (!SDL_RenderPresent(state->renderer))
		ret = true;
	return (ret);
}