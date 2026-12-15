/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:11 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:33:26 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap.h"

static int	ft_calculate_triangle_surface(int a[2], int b[2], int c[2])
{
	return (abs(a[0] * (b[1] - c[1]) + b[0]
			* (c[1] - a[1]) + c[0] * (a[1] - b[1])));
}

static void	ft_set_player_points(int tri_points[3][2],
			float player_dirs[2], int square_size)
{
	int	m_tbtc[2];
	int	width;
	int	height;

	width = square_size / 4;
	height = square_size / 2 - square_size / 5;
	m_tbtc[0] = square_size / 2 + height * -player_dirs[0];
	m_tbtc[1] = square_size / 2 + height * -player_dirs[1];
	tri_points[0][0] = square_size / 2 + height * player_dirs[0];
	tri_points[0][1] = square_size / 2 + height * player_dirs[1];
	tri_points[1][0] = m_tbtc[0] + width * -player_dirs[1];
	tri_points[1][1] = m_tbtc[1] + width * player_dirs[0];
	tri_points[2][0] = m_tbtc[0] + width * player_dirs[1];
	tri_points[2][1] = m_tbtc[1] + width * -player_dirs[0];
}

static int	ft_isintriangle(int tri_points[3][2], int i, int j)
{
	int	triangle_surface;
	int	a_triangle_surface;
	int	b_triangle_surface;
	int	c_triangle_surface;

	triangle_surface = ft_calculate_triangle_surface(tri_points[0],
			tri_points[1], tri_points[2]);
	a_triangle_surface = ft_calculate_triangle_surface((int []){j, i},
			tri_points[0], tri_points[1]);
	b_triangle_surface = ft_calculate_triangle_surface((int []){j, i},
			tri_points[1], tri_points[2]);
	c_triangle_surface = ft_calculate_triangle_surface((int []){j, i},
			tri_points[2], tri_points[0]);
	return (a_triangle_surface + b_triangle_surface
		+ c_triangle_surface == triangle_surface);
}

void	ft_draw_player(t_data *data, size_t x, size_t y)
{
	int		tri_points[3][2];
	int		i;
	int		j;
	int		square_size;
	t_img	canvas;

	square_size = MINIMAP_BLOCK_CONSTANT / data->map.radius;
	ft_set_player_points(tri_points,
		(float []){data->mobility.dir_x, data->mobility.dir_y}, square_size);
	i = 0;
	canvas = data->arry_img[data->num_img];
	while (i < square_size)
	{
		j = 0;
		while (j < square_size)
		{
			if (ft_isintriangle(tri_points, i, j))
				*(unsigned int *)(canvas.addr + ((i + y - (square_size) / 2)
							* WIDTH + j + x - (square_size / 2))
						* canvas.bits_per_pixel / 8) = PLAYER_COLOR;
			j++;
		}
		i++;
	}
}
