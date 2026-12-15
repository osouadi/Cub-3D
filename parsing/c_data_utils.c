/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_data_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:23 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:26:02 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_init_player(void **player_mobility_pointers,
	float pos_cord[2], float vi_cord[2])
{
	t_player	*player;
	t_mobility	*mv;

	player = ((t_player **)player_mobility_pointers)[0];
	mv = ((t_mobility **)player_mobility_pointers)[1];
	mv->dir_x = pos_cord[0];
	mv->dir_y = pos_cord[1];
	player->x = vi_cord[0];
	player->y = vi_cord[1];
}

int	ft_init_rays(t_ray *ray, size_t size)
{
	ray->arry_rays = malloc(sizeof(float) * size);
	if (!ray->arry_rays)
		return (0);
	ray->arry_angle = malloc(sizeof(float) * size);
	if (!ray->arry_angle)
		return (free(ray->arry_rays), 0);
	ray->x = malloc(sizeof(float) * size);
	if (!ray->x)
		return (free(ray->arry_rays), free(ray->arry_angle), 0);
	ray->y = malloc(sizeof(float) * size);
	if (!ray->y)
		return (free(ray->arry_rays), free(ray->arry_angle), free(ray->x), 0);
	ray->hit_v = malloc(sizeof(int) * size);
	if (!ray->hit_v)
		return (free(ray->arry_rays), free(ray->arry_angle),
			free(ray->x), free(ray->y), 0);
	ray->is_door = malloc(sizeof(int) * size);
	if (!ray->is_door)
		return (free(ray->arry_rays), free(ray->arry_angle),
			free(ray->x), free(ray->y), free(ray->hit_v), 0);
	return (1);
}

static int	ft_init_frames(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < 9)
	{
		if (!ft_init_img(data->mlx, &data->frames[i], 0))
			return (0);
		i++;
	}
	return (1);
}

static int	ft_init_wall_imgs(t_data *data)
{
	if (!ft_init_img(data->mlx, &data->map.no_texture, 1))
		return (ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_init_img(data->mlx, &data->map.so_texture, 1))
		return (ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_init_img(data->mlx, &data->map.we_texture, 1))
		return (ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_init_img(data->mlx, &data->map.ea_texture, 1))
		return (ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_init_img(data->mlx, &data->map.door, 0))
		return (ft_destroy_map(data->mlx, &data->map), 0);
	return (1);
}

int	ft_load_all_sprites(t_data *data)
{
	if (!ft_init_wall_imgs(data))
		return (free(data->mlx), 0);
	if (!ft_init_frames(data))
		return (free(data->mlx), ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_init_empty_img(data->mlx, &data->arry_img[0], WIDTH, HEIGHT))
		return (ft_destroy_frames(data->mlx, data->frames, 9),
			ft_destroy_map(data->mlx, &data->map),
			free(data->mlx), 0);
	data->img = data->arry_img[0];
	if (!ft_init_empty_img(data->mlx, &data->arry_img[1], WIDTH, HEIGHT))
		return (ft_destroy_frames(data->mlx, data->frames, 9),
			ft_destroy_map(data->mlx, &data->map),
			ft_destroy_img(data->mlx, &data->arry_img[0]),
			free(data->mlx), 0);
	return (1);
}
