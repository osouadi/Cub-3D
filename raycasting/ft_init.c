/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:59 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 09:26:00 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

void	ft_mv_up_down_map(t_data *data)
{
	if (data->movements.top
		&& data->map.camera_points[1] - (SIZE / 2) - (HEIGHT / 2) >= 0)
		data->map.camera_points[1] -= (SIZE / 2);
	else if (data->movements.down
		&& data->map.camera_points[1]
		+ (SIZE / 2) + (HEIGHT / 2) <= data->map.height * SIZE)
		data->map.camera_points[1] += (SIZE / 2);
	else if (data->movements.m_left
		&& data->map.camera_points[0] - (SIZE / 2) - (WIDTH / 2) >= 0)
		data->map.camera_points[0] -= (SIZE / 2);
	else if (data->movements.m_right
		&&data->map.camera_points[0] + (SIZE / 2)
		+ (WIDTH / 2) <= data->map.width * SIZE)
		data->map.camera_points[0] += (SIZE / 2);
}

static void	ft_init_player_data(t_data *data)
{
	data->mobility.move_speed = 4;
	data->player.radius = 4;
	data->mobility.rotation_angle = 0.02;
	data->mobility.rotation_speed = 15;
	data->mobility.move_speed_add = 1;
	data->movements.top = 0;
	data->movements.down = 0;
	data->movements.right = 0;
	data->movements.left = 0;
	data->mobility.mouse_pos = 0;
	data->mobility.mouse_is_moving = 0;
	data->movements.m_right = 0;
	data->movements.m_left = 0;
	data->player.open = 0;
	data->mobility.rotation_speed_add = 0;
	data->mobility.increment = 0;
	data->mobility.decrement = 0;
}

void	ft_init_window(t_data *data, int i)
{
	ft_init_player_data(data);
	while (i < WIDTH)
	{
		data->ray.arry_rays[i] = 0;
		data->ray.arry_angle[i] = 0;
		data->ray.x[i] = 0;
		data->ray.y[i] = 0;
		data->ray.hit_v[i] = 0;
		data->ray.is_door[i] = 0;
		i++;
	}
}
