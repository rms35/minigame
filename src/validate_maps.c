#include "../includes/minigame.h"

static bool is_valid_node(const int pos, const int width, const int height)
{
	bool	valid = true;

	int new_pos = pos - 1;
	if (new_pos % width == 0 || new_pos % width == width - 1 || new_pos < 0
		|| new_pos >= (height * width) - width)
		valid = false;
	new_pos = pos + 1;
	if (new_pos % width == 0 || new_pos % width == width - 1 || new_pos < 0
		|| new_pos >= (height * width) - width)
		valid = false;
	new_pos = pos + width;
	if (new_pos % width == 0 || new_pos % width == width - 1 || new_pos < 0
		|| new_pos >= (height * width) - width)
		valid = false;
	new_pos = pos - width;
	if (new_pos % width == 0 || new_pos % width == width - 1 || new_pos < 0
		|| new_pos >= (height * width) - width)
		valid = false;
	if (!valid)
		show_error("Invalid map\n", strlen("Invalid map\n"));
	return (valid);
}

static bool	get_player_pos(t_map *map)
{
	int		i = 0;
	bool	valid_player = false;
	int		pos = 0;


	while (map->map[i])
	{
		if (map->map[i] == 'P')
		{
			map->player_x = i % map->width;
			map->player_y = i / map->height;
			valid_player = true;
			pos = i;
		}
		i++;
	}
	if (pos % map->width == 0 || pos < map->width || pos % map->width == map->width
		- 1 || pos >= (map->height * map->width) - map->width)
		valid_player = false;
	return (valid_player);
}

static int	add_node(t_node *current, t_node *node, const int pos)
{
	while (current->next)
		current = current->next;
	current->next = node;
	node->pos = pos;
	return (sizeof(t_node));
}

static bool	flood_fill(t_node *queue, const t_map *map)
{
	int	i = 0;
	t_node	*current = queue;
	queue->pos = map->player_x + (map->player_y * map->width);
	map->map[queue->pos] = ' ';
	while (current)
	{
		if (current->visited == false)
		{
			if (!is_valid_node(current->pos, map->width, map->height))
					return (false);
			if (map->map[current->pos + map->width] == ' ')
				i += add_node(current, queue + i, current->pos + map->width);
			if (map->map[current->pos - 1] == ' ')
				i += add_node(current, queue + i, current->pos - 1);
			if (map->map[current->pos - 1] == ' ')
				i += add_node(current, queue + i, current->pos + 1);
			if (map->map[current->pos - map->width] == ' ')
				i += add_node(current, queue + i, current->pos - map->width);
			current->visited = true;
			current = current->next;
		}
	}
	return (true);
}

bool	is_valid_map(t_map *map)
{
	if (!get_player_pos(map))
	{
		show_error("Error in player position in map\n", strlen("Error in player"
															 " position in map\n"));
		return (false);
	}
	t_node *queue = calloc(1, sizeof(t_node));
	if (!queue)
	{
		show_error("Error allocating memory for queue\n",  strlen("Error "
																"allocating memory for queue\n"));
		return (false);
	}
	bool	valid = true;
	if (!flood_fill(queue, map))
		valid = false;
	if (!valid)
		show_error("Invalid map\n", strlen("Invalid map\n"));
	free(queue);
	return (valid);
}