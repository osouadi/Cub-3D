/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_map.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:41 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/09 10:54:29 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	ft_get_player_position(char **map_data,
	size_t i, size_t j, void **player_mobility_pointers)
{
	t_identifiers	result;

	result = NIL;
	if (map_data[i][j] == 'N')
		return (ft_init_player(player_mobility_pointers, (float []){0, -1},
			(float []){j * SIZE + SIZE / 2, i * SIZE + SIZE / 2}),
			map_data[i][j] = '0', 1);
	else if (map_data[i][j] == 'S')
		return (ft_init_player(player_mobility_pointers, (float []){0, 1},
			(float []){j * SIZE + SIZE / 2, i * SIZE + SIZE / 2}),
			map_data[i][j] = '0', 1);
	else if (map_data[i][j] == 'W')
		return (ft_init_player(player_mobility_pointers, (float []){-1, 0},
			(float []){j * SIZE + SIZE / 2, i * SIZE + SIZE / 2}),
			map_data[i][j] = '0', 1);
	else if (map_data[i][j] == 'E')
		return (ft_init_player(player_mobility_pointers, (float []){1, 0},
			(float []){j * SIZE + SIZE / 2, i * SIZE + SIZE / 2}),
			map_data[i][j] = '0', 1);
	return (0);
}

static int	ft_find_player_starting_pos(char **map,
	t_player *player, t_mobility *mobility)
{
	size_t	i;
	size_t	j;
	int		found;

	i = 0;
	found = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (!ft_check_existing_tiles(map[i][j]) || found > 1)
				return (ft_printf(2, "\e[31;1mError\e[0m\
\nunidentified node or more than one player in the map\n", NULL), 0);
			found += ft_get_player_position(map, i, j,
					(void *[]){player, mobility});
			j++;
		}
		i++;
	}
	if (found != 1)
		return (ft_printf(2, "\e[31;1mError\e[0m\
\nno player stating position is found in this map\n", NULL), 0);
	return (1);
}

static int	ft_check_valid_envirement(char **map,
	size_t i, size_t j, size_t *map_sizes)
{
	if (i == 0 || j == 0 || j == map_sizes[i] - 1)
		return (0);
	if (!map[i + 1])
		return (0);
	if (map_sizes[i - 1] < j || map_sizes[i + 1] < j)
		return (0);
	if (map[i][j] == '0')
		return (ft_check_valid_tile(map[i], j - 1)
			&& ft_check_valid_tile(map[i], j + 1)
			&& ft_check_valid_tile(map[i - 1], j)
			&& ft_check_valid_tile(map[i + 1], j));
	else
		return (map[i][j - 1] != ' ' && map[i][j + 1] != ' '
			&& map[i - 1][j] != ' ' && map[i + 1][j] != ' '
			&& ((map[i][j - 1] == '1' && map[i][j + 1] == '1')
			|| (map[i - 1][j] == '1' && map[i + 1][j] == '1')));
}

int	ft_check_map_viability(char **map, size_t *map_sizes)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if ((map[i][j] == '0' || map[i][j] == 'D')
				&& !ft_check_valid_envirement(map, i, j, map_sizes))
				return (ft_printf(2,
						"\e[31;1mError\e[0m\nInvalid map layout\n",
						NULL), 0);
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_init_map(int fd,
	t_map *map, t_player *player, t_mobility *mobility)
{
	if (!ft_set_file_identifiers(fd, map))
		return (0);
	if (!ft_get_map_data(fd, map))
		return (free(map->no_texture.texture_path),
			free(map->so_texture.texture_path),
			free(map->we_texture.texture_path),
			free(map->ea_texture.texture_path), 0);
	ft_empty_minimap(map->minimap_data, map->map_sizes);
	if (!ft_find_player_starting_pos(map->map_data, player, mobility))
		return (free(map->no_texture.texture_path),
			free(map->so_texture.texture_path),
			free(map->we_texture.texture_path),
			free(map->ea_texture.texture_path),
			ft_free_string_array(map->map_data),
			ft_free_string_array(map->minimap_data), 0);
	map->door.texture_path = "assets/door-1.xpm";
	return (1);
}
