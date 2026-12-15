/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_raycasting_util.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:20 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/05 10:14:21 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

float	ft_normalize(float angle)
{
	while (angle < 0)
		angle += 2 * M_PI;
	while (angle > 2 * M_PI)
		angle -= 2 * M_PI;
	return (angle);
}

void	ft_mlx_pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = data->img.addr + (y * data->img.line_length
			+ x * (data->img.bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

int	ft_get_data_for_ray(t_data *data, float angle)
{
	data->player.is_ray_facing_down = 0;
	data->player.is_ray_facing_up = 0;
	data->player.is_ray_facing_right = 0;
	data->player.is_ray_facing_left = 0;
	if (angle > 0 && angle < M_PI)
		data->player.is_ray_facing_down = 1;
	else
		data->player.is_ray_facing_up = 1;
	if (angle < 0.5 * M_PI || angle > 1.5 * M_PI)
		data->player.is_ray_facing_right = 1;
	else
		data->player.is_ray_facing_left = 1;
	return (1);
}
