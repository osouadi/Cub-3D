/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_points_int_util.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:11 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:58:04 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

void	ft_git_first_cord_v(t_data *data,
	float *x_first, float *y_first, float angle_rad)
{
	*x_first = floorf((data->player.x) / SIZE) * SIZE;
	if (data->player.is_ray_facing_right)
		*x_first += SIZE;
	*y_first = (data->player.y)
		+ ((*x_first - data->player.x) * tanf(angle_rad));
}

float	ft_special_angle(t_data *data, float x_first, float y_first, int j)
{
	int	x;
	int	y;

	x = (int)(x_first / SIZE);
	y = (int)(y_first / SIZE);
	if (x > 0 && y > 0
		&& data->map.map_data[y - 1][x] == '1' &&
		data->map.map_data[y][x - 1] == '1')
	{
		return (ft_git_size(data, x_first, y_first, j));
	}
	return (-1);
}

float	ft_is_faile(t_data *data, int j)
{
	if (j >= 0)
	{
		data->ray.x[j] = 0;
		data->ray.y[j] = 0;
	}
	return (3.402823466 * powf(10, 38));
}

int	ft_check_wall_or_index(t_data *data, int y_v, int x_v, int j)
{
	int	width;

	if (y_v < (data->map.height))
		width = data->map.map_sizes[y_v];
	else
		return (2);
	if (x_v < 0 || x_v > width || y_v < 0 || y_v > (data->map.height))
		return (2);
	if (data->map.map_data[y_v][x_v] == '1'
		|| data->map.map_data[y_v][x_v] == 'D')
	{
		if (data->map.map_data[y_v][x_v] == 'D')
			data->ray.is_door[j] = 1;
		else
			data->ray.is_door[j] = 0;
		return (1);
	}
	return (0);
}

int	ft_increment_first_cord_v(t_data *data,
	float *x_first, float *y_first, int j)
{
	int		y_v;
	int		x_v;
	float	xstep;
	float	ystep;
	int		bo;

	ft_git_steps_v(data, &xstep, &ystep, data->ray.arry_angle[j]);
	while ((*x_first >= 0 && *x_first < (data->map.width * 32))
		&& (*y_first >= 0 && *y_first < (data->map.height * 32)))
	{
		y_v = (int)(*y_first / SIZE);
		if (data->player.is_ray_facing_left)
			x_v = (int)((*x_first - 0.001) / SIZE);
		else
			x_v = (int)(*x_first / SIZE);
		bo = ft_check_wall_or_index(data, y_v, x_v, j);
		if (bo)
			return (bo);
		else
		{
			*x_first += xstep;
			*y_first += ystep;
		}
	}
	return (0);
}
