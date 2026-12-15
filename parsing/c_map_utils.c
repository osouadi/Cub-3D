/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_map_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:39 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/09 10:03:48 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	ft_check_color_whith_identifier(char *line, int *color)
{
	long	red;
	long	green;
	long	blue;

	line = ft_atoi(line, &red);
	if (!line || *line != ',' || red < 0 || red > 255)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nwrong color format: R,G,B\n", NULL), 0);
	line++;
	line = ft_atoi(line, &green);
	if (!line || *line != ',' || green < 0 || green > 255)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nwrong color format: R,G,B\n", NULL), 0);
	line++;
	line = ft_atoi(line, &blue);
	if (!line || !*line || *line != '\n' || blue < 0 || blue > 255)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nwrong color format: R,G,B\n", NULL), 0);
	*color = 0;
	ft_strncpy((char *)color, (char *)&blue, 1);
	ft_strncpy((char *)color + 1, (char *)&green, 1);
	ft_strncpy((char *)color + 2, (char *)&red, 1);
	return (1);
}

static int	ft_check_and_fill_with_identifier(char *line,
	t_identifiers id, t_map *map)
{
	if (id == NORTH && !ft_check_texture_path(line + 3, &map->no_texture))
		return (0);
	else if (id == SOUTH && !ft_check_texture_path(line + 3, &map->so_texture))
		return (0);
	else if (id == WEST && !ft_check_texture_path(line + 3, &map->we_texture))
		return (0);
	else if (id == EAST && !ft_check_texture_path(line + 3, &map->ea_texture))
		return (0);
	else if (id == FLOOR
		&& !ft_check_color_whith_identifier(line + 2, &map->f_color))
		return (0);
	else if (id == CEILING
		&& !ft_check_color_whith_identifier(line + 2, &map->c_color))
		return (0);
	return (1);
}

static int	ft_get_file_identifiers(int fd,
	t_map *map, t_identifiers *identifiers, size_t i)
{
	char	*line;

	if (!ft_get_next_line(fd, &line) || !line)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nfaild to read a line\n", NULL), 0);
	if (line[0] == '\n')
		return (free(line), 2);
	identifiers[i] = ft_check_identifier(line);
	if (identifiers[i] == NIL)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\ninvalid identifier %s\
                 __Λ__\n",
				&line), free(line), ft_get_next_line(-1, &line));
	if (!ft_check_special_id(identifiers, identifiers[i], i))
		return (free(line), ft_get_next_line(-1, &line));
	if (!ft_check_and_fill_with_identifier(line, identifiers[i], map))
		return (free(line), ft_get_next_line(-1, &line));
	return (free(line), 1);
}

int	ft_set_file_identifiers(int fd, t_map *map)
{
	size_t			i;
	int				result;
	t_identifiers	identifiers[6];

	i = 0;
	while (i < 6)
	{
		result = ft_get_file_identifiers(fd, map, identifiers, i);
		if (!result)
			return (free(map->no_texture.texture_path),
				free(map->so_texture.texture_path),
				free(map->we_texture.texture_path),
				free(map->ea_texture.texture_path), 0);
		if (result == 2)
			continue ;
		i++;
	}
	return (1);
}

void	ft_setup_map_data(t_map *map, t_player *player)
{
	int	x;
	int	y;

	x = WIDTH / 2;
	y = HEIGHT / 2;
	if (map->width * SIZE > WIDTH && (int)player->x - WIDTH / 2 >= 0
		&& (int)player->x + WIDTH / 2 < map->width * SIZE)
		x = player->x;
	else if (map->width * SIZE > WIDTH
		&& (int)player->x + WIDTH / 2 > map->width * SIZE)
		x = (map->width * SIZE) - (WIDTH / 2);
	if (map->height * SIZE > HEIGHT && (int)player->y - HEIGHT / 2 >= 0
		&& (int)player->y + HEIGHT / 2 < map->height * SIZE)
		y = player->y;
	else if (map->height * SIZE > HEIGHT
		&& (int)player->y + HEIGHT / 2 > map->height * SIZE)
		y = (map->height * SIZE) - (HEIGHT / 2);
	map->camera_points[0] = x;
	map->camera_points[1] = y;
}
