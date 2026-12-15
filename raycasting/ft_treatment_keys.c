/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_treatment_keys.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:33 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:16:22 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static void	ft_mv_up_down(t_data *data, float new_x, float new_y)
{
	if (data->movements.top)
	{
		new_x = data->player.x + data->mobility.dir_x
			* (data->mobility.move_speed * data->mobility.move_speed_add);
		new_y = data->player.y + data->mobility.dir_y
			* (data->mobility.move_speed * data->mobility.move_speed_add);
		if (ft_it_is_wall(data, new_x, data->player.y))
			data->player.x = new_x;
		if (ft_it_is_wall(data, data->player.x, new_y))
			data->player.y = new_y;
	}
	if (data->movements.down)
	{
		new_x = data->player.x - data->mobility.dir_x
			* (data->mobility.move_speed * data->mobility.move_speed_add);
		new_y = data->player.y - data->mobility.dir_y
			* (data->mobility.move_speed * data->mobility.move_speed_add);
		if (ft_it_is_wall(data, new_x, data->player.y))
			data->player.x = new_x;
		if (ft_it_is_wall(data, data->player.x, new_y))
			data->player.y = new_y;
	}
}

static void	ft_other_positions(t_data *data, int bo)
{
	ft_mv_up_down(data, 0, 0);
	if (data->player.open)
		ft_start_my_line(data);
	else
		ft_start_my_line(data);
	if (data->show_full_map || data->movements.space || data->movements.down
		|| data->movements.top || data->movements.left
		|| data->movements.right || data->movements.m_right
		|| data->movements.m_left || data->player.open || !bo
		|| data->mobility.decrement || data->mobility.increment)
		ft_redraw_map(data);
	if (data->mobility.mouse_pos != -1)
	{
		data->movements.left = 0;
		data->movements.right = 0;
		data->mobility.mouse_pos = -1;
		data->mobility.rotation_speed_add = 0;
	}
}

static void	ft_change_fv(t_data *data, float rotation_angle, float old_dir_x)
{
	if (data->movements.left)
	{
		rotation_angle = (-data->mobility.rotation_speed) * (M_PI / 180);
		old_dir_x = data->mobility.dir_x;
		data->mobility.dir_x = data->mobility.dir_x
			* cosf(rotation_angle)
			- data->mobility.dir_y * sinf(rotation_angle);
		data->mobility.dir_y = old_dir_x * sinf(rotation_angle)
			+ data->mobility.dir_y * cosf(rotation_angle);
	}
	if (data->movements.right)
	{
		rotation_angle = (data->mobility.rotation_speed) * (M_PI / 180);
		old_dir_x = data->mobility.dir_x;
		data->mobility.dir_x = data->mobility.dir_x
			* cosf(rotation_angle)
			- data->mobility.dir_y * sinf(rotation_angle);
		data->mobility.dir_y = old_dir_x * sinf(rotation_angle)
			+ data->mobility.dir_y * cosf(rotation_angle);
	}
}

static void	ft_move_to_sides(t_data *data, float new_y, float new_x)
{
	if (data->movements.m_right)
	{
		new_y = data->player.y
			+ (data->mobility.dir_x * data->mobility.move_speed);
		new_x = data->player.x
			- (data->mobility.dir_y * data->mobility.move_speed);
		if (ft_it_is_wall(data, new_x, (data->player.y)))
			data->player.x = new_x;
		if (ft_it_is_wall(data, (data->player.x), new_y))
			data->player.y = new_y;
	}
	if (data->movements.m_left)
	{
		new_y = data->player.y
			- (data->mobility.dir_x * data->mobility.move_speed);
		new_x = data->player.x
			+ (data->mobility.dir_y * data->mobility.move_speed);
		if (ft_it_is_wall(data, new_x, (data->player.y)))
			data->player.x = new_x;
		if (ft_it_is_wall(data, (data->player.x), new_y))
			data->player.y = new_y;
	}
}

int	ft_change_position(t_data *data)
{
	static int	bo;

	if (!data->show_full_map)
	{
		ft_change_fv(data, 0, 0);
		if (!data->movements.top && !data->movements.down)
			ft_move_to_sides(data, 0, 0);
		ft_other_positions(data, bo);
		bo = 1;
	}
	else
	{
		if (data->movements.down || data->movements.top
			|| data->movements.m_right || bo
			|| data->movements.m_left)
		{
			ft_mv_up_down_map(data);
			ft_draw_full_map(data);
			mlx_put_image_to_window(data->mlx,
				data->window, data->img.img, 0, 0);
		}
		bo = 0;
	}
	return (1);
}
