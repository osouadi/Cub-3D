/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tre_wall_collision.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:29 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/05 10:14:30 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

int	ft_it_is_wall(t_data *data, float new_x, float new_y)
{
	int	x;
	int	y;
	int	r;

	r = 8;
	x = (int)((new_x - r) / SIZE);
	y = (int)((new_y - r) / SIZE);
	if (data->map.map_data[y][x] == '1' || data->map.map_data[y][x] == 'D')
		return (0);
	x = (int)((new_x + r) / SIZE);
	y = (int)((new_y - r) / SIZE);
	if (data->map.map_data[y][x] == '1' || data->map.map_data[y][x] == 'D')
		return (0);
	x = (int)((new_x - r) / SIZE);
	y = (int)((new_y + r) / SIZE);
	if (data->map.map_data[y][x] == '1' || data->map.map_data[y][x] == 'D')
		return (0);
	x = (int)((new_x + r) / SIZE);
	y = (int)((new_y + r) / SIZE);
	if (data->map.map_data[y][x] == '1' || data->map.map_data[y][x] == 'D')
		return (0);
	return (1);
}
