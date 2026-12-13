
#include <stdio.h>

#include "../includes/minigame.h"

static char	*load_map(const char *file)
{
	size_t	n;
	char	*map = (char *)SDL_LoadFile(file, &n);
	if (!map)
	{
		const char * error = SDL_GetError();
		show_error(error, strlen(error));
		return (nullptr);
	}
	return (map);
}

void	free_maps(t_map **maps, const int maps_num)
{
	int	i = 0;
	while (i <=	 maps_num)
	{
		SDL_free(maps[i]->map);
		i++;
	}
	free(*maps);
}

static int	get_map_height(const char *map)
{
	int	i = 0;
	int	height = 0;
	while (map[i])
	{
		if (map[i] == '\n')
			height++;
		i++;
	}
	return (++height);
}

static int	get_map_width(const char *map)
{
	int	i = 0;
	while (map[i] != '\n' && map[i] != '\0')
		i++;
	return (i);
}

t_map	*get_maps()
{
	char	**map_files = get_map_files();
	if (!map_files)
		return (nullptr);
	int i = 0;
	while (map_files[i])
		i++;
	const int	maps_num = i - 1;
	i = 0;
	t_map	*maps = calloc(maps_num + 1, sizeof(t_map));
	if (!maps)
	{
		show_error("Error allocating memory for the map files\n", strlen("Error"
				" allocating memory for the map files\n"));
		free_map_files(map_files);
		return (nullptr);
	}
	maps->n_maps = maps_num;
	while (i <= maps_num)
	{
		maps[i].map = load_map(map_files[i]);
		maps[i].height = get_map_height(maps[i].map);
		maps[i].width = get_map_width(maps[i].map);
		if (!maps[i].map || is_valid_map(&maps[i]) == false)
		{
			free_maps(&maps, maps_num);
			free_map_files(map_files);
			return (nullptr);
		}
		i++;
	}
	free_map_files(map_files);
	return (maps);
}