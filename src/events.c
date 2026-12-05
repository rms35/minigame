# include "../includes/minigame.h"

bool	process_events(const SDL_Event *event)
{
	if (event->type == SDL_EVENT_QUIT)
		return (false);
	else 
	{
		return (true);
	}

}