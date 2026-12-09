# include "../includes/minigame.h"

bool	process_events(const SDL_Event *event, t_SDL_state *state)
{
	if (event->type == SDL_EVENT_QUIT)
		return (false);
	if (event->type == SDL_EVENT_WINDOW_RESIZED)
	{
		state->window_width = event->window.data1;
		state->window_height = event->window.data2;
		return (true);
	}
	return (true);
}