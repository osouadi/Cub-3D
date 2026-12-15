/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_git_pix_from_tex_util.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:44 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:06:43 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static void	ft_git_width_door(t_data *data,
	float *offset, int *texture_width, int i)
{
	if (data->ray.is_door[i] && data->ray.hit_v[i])
	{
		*offset = data->ray.y[i] - (floorf(data->ray.y[i] / SIZE) * SIZE);
		*texture_width = data->map.door.width;
	}
	else if (data->ray.is_door[i] && !data->ray.hit_v[i])
	{
		*texture_width = data->map.door.width;
		*offset = data->ray.x[i] - (floorf(data->ray.x[i] / SIZE) * SIZE);
	}
}

static void	ft_git_width_of_tex(t_data *data,
	float *offset, int *texture_width, int i)
{
	*texture_width = 0;
	*offset = 0;
	if (data->ray.hit_v[i] && !data->ray.is_door[i])
	{
		*offset = data->ray.y[i] - (floorf(data->ray.y[i] / SIZE) * SIZE);
		if (data->player.is_ray_facing_left)
			*texture_width = data->map.we_texture.width;
		else
			*texture_width = data->map.ea_texture.width;
	}
	else if (!data->ray.hit_v[i] && !data->ray.is_door[i])
	{
		*offset = data->ray.x[i] - (floorf(data->ray.x[i] / SIZE) * SIZE);
		if (data->player.is_ray_facing_up)
			*texture_width = data->map.no_texture.width;
		else
			*texture_width = data->map.so_texture.width;
	}
	else
		ft_git_width_door(data, offset, texture_width, i);
}

int	ft_git_start_textures(t_data *data, int *start_tex, int i)
{
	float	offset;
	float	hit;
	int		texture_width;

	ft_get_data_for_ray(data, data->ray.arry_angle[i]);
	ft_git_width_of_tex(data, &offset, &texture_width, i);
	if (offset > 32)
		offset = 32;
	hit = offset / SIZE;
	if (hit < 0.0f)
		hit = 0.0f;
	if (hit > 1.0f)
		hit = 1.0f;
	*start_tex = (int)(hit * texture_width);
	if (*start_tex < 0)
		*start_tex = 0;
	if (*start_tex > texture_width)
		*start_tex = texture_width;
	if ((data->ray.hit_v[i] && data->player.is_ray_facing_left)
		|| (!data->ray.hit_v[i] && data->player.is_ray_facing_up))
		*start_tex = texture_width - 0.001 - *start_tex;
	return (1);
}
