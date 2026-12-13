#ifndef MINIGAME_H
# define MINIGAME_H

// #include <stdlib.h>
#include <unistd.h>
# include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <time.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>

#define WIDTH 1600.0
#define HEIGHT 1000.0
#define PLAYER_SPEED 1000.0
#define PLAYER_SIZE 64
#define MAPS_PATH "maps/"

typedef struct	s_player
{
	float			x;
	float			y;
	SDL_FlipMode	flip;
}	t_player;

typedef struct s_map
{
	char			*map;
	int				width;
	int				height;
	int				player_x;
	int				player_y;
	int				n_maps;
}	t_map;

typedef struct s_node
{
	int				pos;
	struct s_node	*next;
	bool			visited;
}	t_node;

typedef struct	s_SDL_state
{
	const char			*base_dir;
	SDL_Window		*window;
	int32_t			window_width;
	int32_t			window_height;
	SDL_Renderer	*renderer;
	SDL_WindowFlags	flags;
	const bool		*KB_state;
	uint64_t		time;
	double			delta_time;
	t_player		*player;
	t_map			*maps;
	t_map			*current_map;
}	t_SDL_state;

typedef struct	s_assets
{
	SDL_Texture		*player_idle;
}	t_assets;

void	show_error(const char *message, size_t len);

void	free_map_files(char **map_files);
char	**get_map_files();
bool	is_valid_map(t_map *map);
t_map	*get_maps();
void	free_maps(t_map **maps, const int maps_num);

bool	process_events(const SDL_Event *event);
void	update_player(const t_SDL_state *state);

void	clean_state(const t_SDL_state *state);
bool	initialize_state(t_SDL_state *state);
bool	initialize_assets(t_assets *assets, const t_SDL_state *state);
void	destroy_textures(const t_assets *assets);
bool	render(const t_assets *assets, const t_SDL_state *state, SDL_FRect *src);

#endif