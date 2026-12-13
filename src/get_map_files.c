
#include <stdio.h>

#include "../includes/minigame.h"

static bool	is_valid_file(char *file)
{
	if (!file)
	{
		show_error("Error loading map: invalid file extension\n",
			strlen("Error loading map: invalid file extension\n"));
		return (false);
	}
	const size_t	length = strlen(file);
	if (length < 4 || strncmp(file + length - 4, ".map", 4) != 0)
	{
		show_error("Error loading map: invalid file extension\n", strlen("Error"
				" loading map: invalid file extension\n"));
		return (false);
	}
	return (true);
}

static int	count_files()
{
	DIR	*maps_dir = opendir(MAPS_PATH);
	if (!maps_dir)
	{
		show_error("Error opening maps directory\n", strlen("Error opening maps"
														  " directory\n"));
		return (-1);
	}
	int		num_files = 0;
	struct dirent	*maps_dir_entry;
	while ((maps_dir_entry = readdir(maps_dir)))
	{
		if (maps_dir_entry->d_type == DT_REG && is_valid_file(maps_dir_entry->d_name))
			num_files++;
	}
	closedir(maps_dir);
	return (num_files);
}

void	free_map_files(char **map_files)
{
	char **origin = map_files;
	while (*map_files)
	{
		free(*map_files);
		map_files++;
	}
	free(origin);
}

char	**get_map_files()
{
	const int		num_files = count_files();
	if (num_files < 0)
		return (nullptr);
	DIR	*maps_dir = opendir(MAPS_PATH);
	if (!maps_dir)
	{
		show_error("Error opening maps directory\n", strlen("Error opening "
														  "maps directory\n"));
		return (nullptr);
	}
	char	**map_files = calloc(num_files + 1, sizeof(char *));
	if (!map_files)
	{
		show_error("Error loading map: possible OOM\n", strlen("Error loading "
															 "map: possible OOM\n"));
		return (nullptr);
	}
	struct dirent	*maps_dir_entry;
	int i = 0;
	while ((maps_dir_entry = readdir(maps_dir)))
	{
		if (maps_dir_entry->d_type == DT_REG && is_valid_file(maps_dir_entry->d_name))
		{
			map_files[i] = calloc(strlen(maps_dir_entry->d_name) + strlen
				(MAPS_PATH) + 1, sizeof(char));
			if (!map_files[i])
			{
				show_error("Error loading map: possible OOM\n", strlen("Error "
					"loading map: possible OOM\n"));
				free_map_files(map_files);
				closedir(maps_dir);
				return (nullptr);
			}
			strcpy(map_files[i], MAPS_PATH);
			strncpy(map_files[i] + strlen(MAPS_PATH),
				maps_dir_entry->d_name, strlen(maps_dir_entry->d_name));
			i++;
		}
	}
	closedir(maps_dir);
	return (map_files);
}