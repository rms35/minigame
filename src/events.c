#include <stdio.h>

# include "../includes/minigame.h"

bool	process_events(const SDL_Event *event)
{
	if (event->type == SDL_EVENT_QUIT)
		return (false);
	return (true);
}

void	update_player(const t_SDL_state *state)
{
	if (state->KB_state[SDL_SCANCODE_A])
	{
		state->player->x = state->player->x - (float)(PLAYER_SPEED * (float)
			state->delta_time);
		if (state->player->x < PLAYER_SIZE / 2.0)
			state->player->x = (float)(PLAYER_SIZE / 2.0);
		state->player->flip = SDL_FLIP_HORIZONTAL;
	}
	if (state->KB_state[SDL_SCANCODE_D])
	{
		state->player->x = state->player->x + (float)(PLAYER_SPEED * (float)
			state->delta_time);
		if (state->player->x > WIDTH - (float)(PLAYER_SIZE / 2.0))
			state->player->x = WIDTH - (float)(PLAYER_SIZE / 2.0);
		state->player->flip = SDL_FLIP_NONE;
	}
	if (state->KB_state[SDL_SCANCODE_W])
	{
		state->player->y = state->player->y - (float)(PLAYER_SPEED * (float)
			state->delta_time);
		if (state->player->y < PLAYER_SIZE / 2.0)
			state->player->y = (float)(PLAYER_SIZE / 2.0);
	}
	if (state->KB_state[SDL_SCANCODE_S])
	{
		state->player->y = state->player->y + (float)(PLAYER_SPEED * (float)
			state->delta_time);
		if (state->player->y > HEIGHT - (float)PLAYER_SIZE / 2.0)
			state->player->y = HEIGHT - (float) (PLAYER_SIZE / 2.0);
	}
}