#ifndef MINIGAME_H
# define MINIGAME_H

// #include <stdlib.h>
#include <unistd.h>
# include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#define WIDTH 1600
#define HEIGHT 1000

typedef struct	s_SDLstate
{
	SDL_Window		*window;
	SDL_Renderer	*renderer;
	SDL_WindowFlags	flags;
}	t_SDLstate;

typedef struct s_assets
{
	SDL_Texture		*enemy1;
}	t_assets;

bool	process_events(const SDL_Event *event);
void	clean_state(const t_SDLstate *state);
bool	initialze_state(t_SDLstate *state);
bool	initialze_assets(t_assets *assets, const t_SDLstate *state);
void	destroy_textures(const t_assets *assets);
bool	render(const t_assets *assets, const t_SDLstate *state);

#endif