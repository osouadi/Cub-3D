/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_tret_door.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:28 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:06:04 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

void	draw_line(t_data *data, float ray_angle, int i)
{
	float			angle_rad;
	float			player_angle;
	float			fov;

	fov = M_PI / 3.0;
	player_angle = ft_normalize(atan2f(data->mobility.dir_y,
				data->mobility.dir_x));
	angle_rad = player_angle - (fov / 2);
	i = 0;
	while (i < WIDTH)
	{
		ray_angle = ft_normalize(angle_rad + (i * (fov / WIDTH)));
		data->ray.arry_angle[i] = ray_angle;
		data->ray.arry_rays[i] = ft_git_points(data, ray_angle, i);
		i++;
	}
}

static void	ft_line_to_door(t_data *data, float angle, int j, char c)
{
	static int	num;
	float		dir_x;
	float		dir_y;

	while (data->player.open && (j <= 39))
	{
		dir_x = (data->player.x) + (j * cosf(angle));
		dir_y = (data->player.y) + (j * sinf(angle));
		c = data->map.map_data[(int)(dir_y / SIZE)][(int)(dir_x / SIZE)];
		if (c == '1')
			return ;
		j++;
	}
	if (data->player.open && !num)
	{
		num++;
		if (c == 'D')
			data->map.map_data[(int)(dir_y / SIZE)][(int)(dir_x / SIZE)] = 'O';
		else if (c == 'O')
			data->map.map_data[(int)(dir_y / SIZE)][(int)(dir_x / SIZE)] = 'D';
	}
	else if (!data->player.open && num)
		num = 0;
}

int	ft_start_my_line(t_data *data)
{
	float			player_angle;

	player_angle = ft_normalize(atan2(data->mobility.dir_y,
				data->mobility.dir_x));
	ft_line_to_door(data, player_angle, 0, '\0');
	return (1);
}
