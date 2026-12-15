/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_points_int_other_util.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:07 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/05 10:14:08 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

float	ft_git_size(t_data *data, float x_first, float y_first, int j)
{
	float	dx;
	float	dy;
	float	size;

	dx = x_first - (data->player.x);
	dy = y_first - (data->player.y);
	size = sqrtf(fabsf((dx * dx) + (dy * dy)));
	if (j >= 0)
	{
		data->ray.x[j] = x_first;
		data->ray.y[j] = y_first;
	}
	return (size);
}

void	ft_git_steps_v(t_data *data,
	float *xstep, float *ystep, float angle_rad)
{
	*xstep = SIZE;
	if (data->player.is_ray_facing_left)
		*xstep *= -1;
	*ystep = tanf(angle_rad) * *xstep;
	if ((data->player.is_ray_facing_up && *ystep > 0)
		|| (data->player.is_ray_facing_down && *ystep < 0))
		*ystep *= -1;
}

void	ft_git_steps_h(t_data *data,
	float *xstep, float *ystep, float angle_rad)
{
	*ystep = SIZE;
	if (data->player.is_ray_facing_up)
		*ystep *= -1;
	*xstep = *ystep / tanf(angle_rad);
	if ((data->player.is_ray_facing_left && *xstep > 0)
		|| (data->player.is_ray_facing_right && *xstep < 0))
		*xstep *= -1;
}
