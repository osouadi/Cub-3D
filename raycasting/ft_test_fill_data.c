/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_test_fill_data.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:26 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/05 10:14:27 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

int	ft_test_fill_data(t_data *data)
{
	int		fd;
	int		y;
	char	*line;

	y = 0;
	data->map.map_data = malloc(sizeof(char *) * (24 + 1));
	if (!data->map.map_data)
		return (0);
	fd = open("maps_test/map_0.cub", O_RDONLY);
	if (fd < 0)
		return (0);
	line = get_next_line(fd);
	while (line)
	{
		data->map.map_data[y] = line;
		line = get_next_line(fd);
		y++;
	}
	data->map.map_data[y] = NULL;
	close(fd);
	return (1);
}
