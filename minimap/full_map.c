/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   full_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:12:07 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:32:58 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap.h"

static int	ft_isplayer(t_player player, int x, int y)
{
	int	r;
	int	i;
	int	j;

	i = player.y - y;
	j = player.x - x;
	r = SIZE / 2;
	return (i * i + j * j <= r * r);
}

static int	ft_get_color(t_map map, t_player player, int x, int y)
{
	if (map.width > WIDTH / SIZE)
		x = x + (map.camera_points[0] - WIDTH / 2);
	if (map.height > HEIGHT / SIZE)
		y = y + (map.camera_points[1] - HEIGHT / 2);
	if ((size_t)(x / SIZE) >= map.map_sizes[y / SIZE])
		return (0);
	if (ft_isplayer(player, x, y))
		return (PLAYER_COLOR);
	x /= SIZE;
	y /= SIZE;
	if (map.minimap_data[y][x] == '2')
		return (UNDISCOVERD_COLOR);
	else if (map.minimap_data[y][x] == '1')
		return (WALL_COLOR);
	else if (map.minimap_data[y][x] == 'D')
		return (C_DOOR_COLOR);
	else if (map.minimap_data[y][x] == 'O')
		return (O_DOOR_COLOR);
	return (0);
}

static void	ft_fill_map(t_data *data, t_img canvas, int params[2], int point[2])
{
	int	i;
	int	j;
	int	color;
	int	width;
	int	height;

	i = point[0];
	j = point[1];
	width = params[0];
	height = params[1];
	if (i >= HEIGHT / 2 - height / 2 && i <= HEIGHT / 2 + height / 2
		&& j >= WIDTH / 2 - width / 2 && j <= WIDTH / 2 + width / 2)
		color = ft_get_color(data->map, data->player,
				j - (WIDTH / 2 - width / 2),
				i - (HEIGHT / 2 - height / 2));
	else
		color = 0;
	*(int *)(canvas.addr + i * canvas.line_length
			+ j * (canvas.bits_per_pixel / 8)) = color;
}

void	ft_draw_full_map(t_data *data)
{
	int		i;
	int		j;
	int		width;
	int		height;
	t_img	canvas;

	canvas = data->arry_img[data->num_img];
	width = data->map.width * SIZE;
	if (width > WIDTH)
		width = WIDTH;
	height = data->map.height * SIZE;
	if (height > HEIGHT)
		height = HEIGHT;
	i = 0;
	while (i < HEIGHT)
	{
		j = 0;
		while (j < WIDTH)
		{
			ft_fill_map(data, canvas, (int []){width, height}, (int []){i, j});
			j++;
		}
		i++;
	}
}
