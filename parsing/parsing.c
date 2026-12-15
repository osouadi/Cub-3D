/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:44 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:13:45 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_isvalid_extention(char *str, char *ext)
{
	size_t	size;

	size = ft_strlen(str, 0);
	while (size && str[size - 1] != '.')
		size--;
	if (!size)
		return (0);
	return (!ft_strncmp(&str[size], ext, ft_strlen(ext, 0) + 1));
}

int	ft_set_map_data(char *file, t_data *data)
{
	int	fd;

	fd = open(file, O_RDONLY | O_DIRECTORY);
	if (fd != -1)
		return (close(fd), ft_printf(2,
				"\e[31;1mError\e[0m\n%s: is a directory\n",
				&file), 0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\n%s: no such file or directory\n",
				&file), 0);
	if (!ft_init_map(fd, &data->map, &data->player, &data->mobility))
		return (close(fd), 0);
	close(fd);
	if (!ft_check_map_viability(data->map.map_data, data->map.map_sizes))
		return (free(data->map.no_texture.texture_path),
			free(data->map.so_texture.texture_path),
			free(data->map.we_texture.texture_path),
			free(data->map.ea_texture.texture_path),
			ft_free_string_array(data->map.map_data), 0);
	data->map.radius = SIZE * 3;
	return (1);
}
