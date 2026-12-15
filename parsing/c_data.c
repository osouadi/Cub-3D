/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_data.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:26 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:13:27 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_destroy_data(t_data *data)
{
	(free(data->ray.arry_rays), free(data->ray.arry_angle),
		free(data->ray.x), free(data->ray.y),
		free(data->ray.hit_v), free(data->ray.is_door));
	ft_destroy_map(data->mlx, &data->map);
	ft_destroy_img(data->mlx, &data->arry_img[0]);
	ft_destroy_img(data->mlx, &data->arry_img[1]);
	mlx_destroy_window(data->mlx, data->window);
	free(data->mlx);
	exit(0);
}

void	ft_destroy_frames(void *mlx, t_img *frames, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		ft_destroy_img(mlx, &frames[i]);
		i++;
	}
}

void	ft_empty_minimap(char **minimap, size_t *map_sizes)
{
	size_t	i;

	i = 0;
	while (minimap[i])
	{
		ft_memset(minimap[i], '2', map_sizes[i]);
		i++;
	}
}

int	ft_set_mlx_data(t_data *data)
{
	if (!ft_init_rays(&data->ray, WIDTH))
		return (0);
	data->mlx = mlx_init();
	if (!data->mlx)
		return (ft_printf(2,
				"\e[31;0mError\e[0m\nfailed to init mlx\n",
				NULL), ft_destroy_map(data->mlx, &data->map), 0);
	if (!ft_load_all_sprites(data))
		return (0);
	data->window = mlx_new_window(data->mlx, WIDTH, HEIGHT, "./cub3d");
	if (!data->window)
		return (ft_printf(2,
				"\e[31;0mError\e[0m\nfailed to init mlx window\n",
				NULL), ft_destroy_frames(data->mlx, data->frames, 9),
			ft_destroy_frames(data->mlx, data->arry_img, 2),
			ft_destroy_map(data->mlx, &data->map),
			free(data->mlx), 0);
	return (data->show_full_map = 0, 1);
}
