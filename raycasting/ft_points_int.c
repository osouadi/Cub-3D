/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_points_int.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:14 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:15:58 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static float	ft_vertical_intersactions(t_data *data,
	float angle_rad, int j, float bo)
{
	float	x_first;
	float	y_first;

	ft_get_data_for_ray(data, angle_rad);
	ft_git_first_cord_v(data, &x_first, &y_first, angle_rad);
	if (fabs(angle_rad - (M_PI / 4)) < 0.0001f)
	{
		bo = ft_special_angle(data, x_first, y_first, j);
		if (bo >= 0)
			return (bo);
	}
	bo = ft_increment_first_cord_v(data, &x_first, &y_first, j);
	if (bo != 1)
		return (ft_is_faile(data, j));
	return (ft_git_size(data, x_first, y_first, j));
}

static void	ft_git_first_cord_h(t_data *data,
	float *x_first, float *y_first, float angle_rad)
{
	*y_first = floorf((data->player.y) / SIZE) * SIZE;
	if (data->player.is_ray_facing_down)
		*y_first += SIZE;
	*x_first = (data->player.x)
		+ ((*y_first - (data->player.y)) / tanf(angle_rad));
}

static int	ft_increment_first_cord_h(t_data *data,
	float *x_first, float *y_first, int j)
{
	int		x_h;
	int		y_h;
	float	ystep;
	float	xstep;
	int		bo;

	ft_git_steps_h(data, &xstep, &ystep, data->ray.arry_angle[j]);
	while ((*x_first >= 0 && *x_first < (data->map.width * 32))
		&& (*y_first >= 0 && *y_first < (data->map.height * 32)))
	{
		x_h = (int)(*x_first / SIZE);
		if (data->player.is_ray_facing_up)
			y_h = (int)((*y_first - 0.001) / SIZE);
		else
			y_h = (int)(*y_first / SIZE);
		bo = ft_check_wall_or_index(data, y_h, x_h, j);
		if (bo)
			return (bo);
		*x_first += xstep;
		*y_first += ystep;
	}
	return (0);
}

static float	ft_horizontal_intersactions(t_data *data,
	float angle_rad, int j, float bo)
{
	float	x_first;
	float	y_first;

	ft_get_data_for_ray(data, angle_rad);
	if (fabsf(tanf(angle_rad)) < 0.0001)
		return (ft_is_faile(data, j));
	ft_git_first_cord_h(data, &x_first, &y_first, angle_rad);
	if (fabs(angle_rad - (M_PI / 4)) < 0.0001f)
	{
		bo = ft_special_angle(data, x_first, y_first, j);
		if (bo >= 0)
			return (bo);
	}
	bo = ft_increment_first_cord_h(data, &x_first, &y_first, j);
	if (bo != 1)
		ft_is_faile(data, j);
	return (ft_git_size(data, x_first, y_first, j));
}

float	ft_git_points(t_data *data, float angle_rad, int j)
{
	float			size_2;
	float			x;
	float			y;
	int				is_door;
	float			size_1;

	size_1 = ft_horizontal_intersactions(data, angle_rad, j, 0.0);
	x = data->ray.x[j];
	y = data->ray.y[j];
	is_door = data->ray.is_door[j];
	size_2 = ft_vertical_intersactions(data, angle_rad, j, 0);
	if (size_1 > size_2)
	{
		data->ray.hit_v[j] = 1;
		return (size_2);
	}
	else
	{
		data->ray.is_door[j] = is_door;
		data->ray.hit_v[j] = 0;
		data->ray.x[j] = x;
		data->ray.y[j] = y;
		return (size_1);
	}
	return (0);
}
