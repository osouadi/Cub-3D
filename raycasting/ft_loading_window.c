/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_loading_window.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:04 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/05 10:19:52 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static void	ft_animation(t_data *data, int x_offset, int y_offset, int i)
{
	mlx_put_image_to_window(data->mlx,
		data->window, data->frames[i].img, x_offset, y_offset);
}

static void	ft_re_init_images(t_data *data, int *i)
{
	if (*i == 9)
	{
		data->movements.space = 0;
		*i = 0;
	}
	if (data->num_img)
		data->num_img = 0;
	else
		data->num_img = 1;
	data->img = data->arry_img[data->num_img];
	ft_memset(data->img.addr, 0, data->img.line_length * HEIGHT);
	draw_line(data, 0, 0);
	ft_rendering_walls(data, 0, 0);
}

void	ft_redraw_map(t_data *data)
{
	static int	i = 1;
	static int	j;

	ft_re_init_images(data, &i);
	ft_draw_minimap(data, 0, 0);
	mlx_put_image_to_window(data->mlx,
		data->window, data->img.img, 0, 0);
	if (!data->movements.space)
		ft_animation(data, (WIDTH - data->frames[0].width) / 2,
			HEIGHT - data->frames[0].height, 0);
	else
	{
		ft_animation(data, (WIDTH - data->frames[i].width) / 2,
			HEIGHT - data->frames[i].height, i);
		if (j == 3)
		{
			j = 0;
			i++;
		}
		j++;
		if (i == 10)
			ft_animation(data, (WIDTH - data->frames[0].width) / 2,
				HEIGHT - data->frames[0].height, 0);
	}
}

static void	ft_loading_window(t_data *data)
{
	draw_line(data, 0, 0);
	ft_rendering_walls(data, 0, 0);
	ft_draw_minimap(data, 0, 0);
	mlx_put_image_to_window(data->mlx, data->window, data->img.img, 0, 0);
	ft_animation(data, (WIDTH - data->frames[0].width) / 2,
		HEIGHT - data->frames[0].height, 0);
	mlx_hook(data->window, 2, 0, key_press, data);
	mlx_hook(data->window, 3, 0, key_release, data);
	mlx_hook(data->window, 17, 0, ft_close, data);
	mlx_hook(data->window, 6, 0, mouse_move, data);
	mlx_loop_hook(data->mlx, ft_change_position, data);
	mlx_loop(data->mlx);
}

int	ft_start(t_data *data)
{
	ft_init_window(data, 0);
	ft_loading_window(data);
	return (1);
}
