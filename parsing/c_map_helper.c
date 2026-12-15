/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_map_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:36 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:30:14 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	ft_read_map_lines(char **data, char **line, int fd, char *tmp)
{
	while (*line && **line != '\n')
	{
		tmp = *data;
		*data = ft_strnjoin(*data, *line, ft_strlen(*line, 0));
		(free(tmp), free(*line));
		if (!*data)
			return (ft_printf(2,
					"\e[31;1mError\e[0m\nfailed allocation\n",
					NULL), ft_get_next_line(-1, line));
		if (!ft_get_next_line(fd, line))
			return (free(*data), ft_printf(2,
					"\e[31;1mError\e[0m\nfaild to read a line\n", NULL), 0);
	}
	while (*line)
	{
		if (**line != '\n')
			return (ft_printf(2,
					"\e[31;1mError\e[0m\nsplited map\n", NULL),
				free(*line), free(*data), ft_get_next_line(-1, line));
		free(*line);
		if (!ft_get_next_line(fd, line))
			return (free(*data), ft_printf(2,
					"\e[31;1mError\e[0m\nfaild to read a line\n", NULL), 0);
	}
	return (1);
}

static void	ft_get_map_dimentions(t_map *map)
{
	char	**map_data;
	int		line_size;

	map->width = 0;
	map->height = 0;
	map_data = map->map_data;
	while (map_data[map->height])
	{
		line_size = ft_strlen(map_data[map->height], 0);
		if (map->width < line_size)
			map->width = line_size;
		map->height += 1;
	}
}

static int	ft_create_size_array(t_map *map)
{
	int	i;

	map->map_sizes = malloc(sizeof(size_t) * (map->height + 1));
	if (!map->map_sizes)
		return (ft_free_string_array(map->map_data),
			ft_free_string_array(map->minimap_data), 0);
	i = 0;
	while (i < map->height)
	{
		map->map_sizes[i] = ft_strlen(map->map_data[i], 0);
		i++;
	}
	map->map_sizes[i] = 0;
	return (1);
}

static int	ft_fill_maps(t_map *map, char *data)
{
	map->map_data = ft_split(data, '\n');
	if (!map->map_data)
		return (ft_printf(2,
				"e[31mError\e[0m\nfailed allocation\n", NULL), free(data), 0);
	map->minimap_data = ft_split(data, '\n');
	free(data);
	if (!map->map_data)
		return (ft_printf(2,
				"e[31mError\e[0m\nfailed allocation\n", NULL),
			ft_free_string_array(map->minimap_data), 0);
	return (ft_get_map_dimentions(map), ft_create_size_array(map));
}

int	ft_get_map_data(int fd, t_map *map)
{
	char	*line;
	char	*data;

	line = NULL;
	data = NULL;
	while (!line || line[0] == '\n')
	{
		free(line);
		if (!ft_get_next_line(fd, &line))
			return (ft_printf(2,
					"\e[31;1mError\e[0m\nfaild to read a line\n", NULL), 0);
		if (!line)
			return (ft_printf(2,
					"\e[31;1mError\e[0m\nreached end of file with no map\n",
					NULL), 0);
	}
	if (!ft_read_map_lines(&data, &line, fd, NULL))
		return (0);
	return (ft_fill_maps(map, data));
}
