/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_git_pix_from_tex.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:49 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:07:44 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static int	ft_git_correct_tex(t_data *data, t_img *tex, int x)
{
	if (data->ray.hit_v[x] && !data->ray.is_door[x])
	{
		if (data->player.is_ray_facing_left)
			*tex = data->map.we_texture;
		else
			*tex = data->map.ea_texture;
	}
	else if (!data->ray.hit_v[x] && !data->ray.is_door[x])
	{
		if (data->player.is_ray_facing_up)
			*tex = data->map.no_texture;
		else
			*tex = data->map.so_texture;
	}
	else if (data->ray.is_door[x])
		*tex = data->map.door;
	return (1);
}

static int	ft_git_correct_color(t_img tex, float tex_pos, float start_tex)
{
	int	color;
	int	pixel_offset;

	pixel_offset = (int)tex_pos * tex.line_length
		+ (int)start_tex * (tex.bits_per_pixel / 8);
	color = *(int *)(tex.addr + pixel_offset);
	return (color);
}

static int	ft_git_cord_wall_for_tex(float wall_height,
	float *tex_pos, t_img tex, int *wall_top)
{
	int		wall_bottom;

	*wall_top = (HEIGHT / 2) - (wall_height / 2);
	wall_bottom = (HEIGHT / 2) + (wall_height / 2);
	*tex_pos = 0;
	if (*wall_top < 0)
		*tex_pos = (tex.height / wall_height) * (*wall_top * -1);
	if (*wall_top < 0)
		*wall_top = 0;
	if (wall_bottom > HEIGHT)
		wall_bottom = HEIGHT;
	return (wall_bottom);
}

static void	ft_draw_with_solid_color(t_data *data, int x, int wall_top, int y)
{
	if (!y)
	{
		while (y < wall_top)
			ft_mlx_pixel_put(data, x, y++, data->map.c_color);
	}
	else
	{
		while (y < HEIGHT)
			ft_mlx_pixel_put(data, x, y++, data->map.f_color);
	}
}

int	ft_pinting(t_data *data, float wall_height, float start_tex, int x)
{
	int		y;
	float	tex_pos;
	int		wall_top;
	int		wall_bottom;
	t_img	tex;

	ft_get_data_for_ray(data, data->ray.arry_angle[x]);
	ft_git_correct_tex(data, &tex, x);
	wall_bottom = ft_git_cord_wall_for_tex(wall_height,
			&tex_pos, tex, &wall_top);
	ft_draw_with_solid_color(data, x, wall_top, 0);
	y = wall_top;
	while (y < wall_bottom)
	{
		if ((int)tex_pos >= 0 && (int)tex_pos < tex.height
			&& start_tex >= 0 && start_tex < tex.width)
			ft_mlx_pixel_put(data, x, y,
				ft_git_correct_color(tex, tex_pos, start_tex));
		tex_pos += (tex.height / wall_height);
		y++;
	}
	ft_draw_with_solid_color(data, x, wall_top, y);
	return (1);
}
