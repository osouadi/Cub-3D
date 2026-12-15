/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_map_extention.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:31 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:28:38 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_destroy_map(void *mlx, t_map *map)
{
	free(map->map_sizes);
	ft_destroy_img(mlx, &map->no_texture);
	ft_destroy_img(mlx, &map->so_texture);
	ft_destroy_img(mlx, &map->we_texture);
	ft_destroy_img(mlx, &map->ea_texture);
	if (!map->door.texture_path)
		ft_destroy_img(mlx, &map->door);
	ft_free_string_array(map->map_data);
	ft_free_string_array(map->minimap_data);
}

int	ft_check_valid_tile(char *row, size_t column)
{
	return (row[column] == '0' || row[column] == '1' || row[column] == 'D');
}

int	ft_check_existing_tiles(char c)
{
	return (c == '1' || c == '0' || c == ' '
		|| c == 'N' || c == 'S' || c == 'W'
		|| c == 'E' || c == 'D');
}

t_identifiers	ft_check_identifier(char *str)
{
	if (!ft_strncmp(str, "NO ", 3))
		return (NORTH);
	else if (!ft_strncmp(str, "SO ", 3))
		return (SOUTH);
	else if (!ft_strncmp(str, "WE ", 3))
		return (WEST);
	else if (!ft_strncmp(str, "EA ", 3))
		return (EAST);
	else if (!ft_strncmp(str, "F ", 2))
		return (FLOOR);
	else if (!ft_strncmp(str, "C ", 2))
		return (CEILING);
	return (NIL);
}

int	ft_check_special_id(t_identifiers *id_array, t_identifiers id, size_t limit)
{
	size_t	i;

	i = 0;
	while (i < limit)
	{
		if (id == id_array[i])
			return (ft_printf(2, "\e[31;1mError\e[0m\nRepeated id\n", NULL), 0);
		i++;
	}
	return (1);
}
