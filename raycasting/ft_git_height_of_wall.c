/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_git_height_of_wall.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:40 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 09:26:34 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

int	ft_rendering_walls(t_data *data, int i, int text_x)
{
	float	wall_height;
	float	dist_p_plane;
	float	correct_distance;
	float	player_angle;
	float	fov;

	fov = M_PI / 3;
	player_angle = ft_normalize(atan2(data->mobility.dir_y,
				data->mobility.dir_x));
	dist_p_plane = ((WIDTH / 2) / tanf(fov / 2));
	while (i < WIDTH)
	{
		correct_distance = data->ray.arry_rays[i]
			* cosf(data->ray.arry_angle[i] - player_angle);
		wall_height = ((SIZE / correct_distance) * dist_p_plane);
		ft_git_start_textures(data, &text_x, i);
		ft_pinting(data, wall_height, text_x, i);
		i++;
	}
	return (1);
}
