/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:14 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:34:01 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap.h"

static int	ft_pick_color(t_data *data, int x, int y)
{
	int	i;
	int	j;

	i = data->player.y - data->map.radius + (y * data->map.radius / (SIZE * 3));
	j = data->player.x - data->map.radius + (x * data->map.radius / (SIZE * 3));
	if (j < 0 || i < 0 || i >= data->map.height * SIZE
		|| (size_t)j >= data->map.map_sizes[i / SIZE] * SIZE)
		return (0);
	data->map.minimap_data[i / SIZE][j / SIZE] = data->map.map_data[i
		/ SIZE][j / SIZE];
	if (data->map.map_data[i / SIZE][j / SIZE] == '1')
		return (WALL_COLOR);
	else if (data->map.map_data[i / SIZE][j / SIZE] == 'D')
		return (C_DOOR_COLOR);
	else if (data->map.map_data[i / SIZE][j / SIZE] == 'O')
		return (O_DOOR_COLOR);
	else
		return (0);
}

static void	ft_draw_circle(t_data *data, int cords[2], int real_cords[2], int r)
{
	int		color;
	t_img	canvas;

	canvas = data->arry_img[data->num_img];
	if (cords[0] * cords[0] + cords[1] * cords[1] <= r * r)
	{
		if (cords[0] * cords[0] + cords[1] * cords[1] >= r * (r - SIZE / 8)
			&& cords[0] * cords[0] + cords[1] * cords[1] <= r * r)
			color = 0xffffff;
		else
			color = ft_pick_color(data, cords[1] + r, cords[0] + r);
		*(unsigned int *)(canvas.addr
				+ ((cords[0] + r + real_cords[0]) * WIDTH
					+ (cords[1] + r + real_cords[1]))
				* canvas.bits_per_pixel / 8) = color;
	}
}

static void	ft_init_minimap(t_data *data, int x, int y)
{
	int		i;
	int		j;
	int		r;

	r = SIZE * 3;
	i = -r;
	while (i < r)
	{
		j = -r;
		while (j < r)
		{
			ft_draw_circle(data, (int []){i, j}, (int []){y, x}, r);
			j++;
		}
		i++;
	}
}

void	ft_draw_minimap(t_data *data, size_t x, size_t y)
{
	ft_init_minimap(data, x, y);
	ft_draw_player(data, x + SIZE * 3, y + SIZE * 3);
}
