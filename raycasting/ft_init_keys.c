/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init_keys.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:53 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:08:18 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static void	ft_other_keys_press(int keycode, t_data *data)
{
	if (keycode == D)
		data->movements.m_right = 1;
	else if (keycode == A)
		data->movements.m_left = 1;
	else if (keycode == O)
		data->player.open = 1;
	else if (keycode == SPACE)
		data->movements.space = 1;
	else if (keycode == DOWN)
	{
		if (data->map.radius >= SIZE * 12)
			return ;
		data->map.radius += 5 * 2;
		data->mobility.increment = 1;
	}
	else if (keycode == TOP)
	{
		if (data->map.radius <= SIZE * 2)
			return ;
		data->map.radius -= 5 * 2;
		data->mobility.decrement = 1;
	}
}

static void	ft_other_keys_rlease(int keycode, t_data *data)
{
	if (keycode == D)
		data->movements.m_right = 0;
	else if (keycode == A)
		data->movements.m_left = 0;
	else if (keycode == O)
		data->player.open = 0;
	else if (keycode == TOP)
		data->mobility.increment = 0;
	else if (keycode == DOWN)
		data->mobility.decrement = 0;
}

static void	ft_release_all(t_data *data)
{
	data->movements.top = 0;
	data->movements.down = 0;
	data->movements.right = 0;
	data->movements.left = 0;
	data->mobility.move_speed_add = 1;
}

int	key_press(int keycode, void *n_data)
{
	t_data	*data;

	data = (t_data *)n_data;
	if (keycode == W)
		data->movements.top = 1;
	else if (keycode == S)
		data->movements.down = 1;
	else if (keycode == RIGHT)
		data->movements.right = 1;
	else if (keycode == LEFT)
		data->movements.left = 1;
	else if (keycode == M && data->show_full_map == 0)
	{
		ft_setup_map_data(&data->map, &data->player);
		data->show_full_map = 1;
	}
	else if (keycode == M && data->show_full_map != 0)
		data->show_full_map = 0;
	else if (keycode == ESC)
		ft_close(n_data);
	else if (keycode == SHIFT)
		data->mobility.move_speed_add = 2;
	else
		ft_other_keys_press(keycode, data);
	return (1);
}

int	key_release(int keycode, void *n_data)
{
	t_data	*data;

	data = (t_data *)n_data;
	if (keycode == COMMAND)
		ft_release_all(data);
	if (keycode == W || keycode == TOP)
		data->movements.top = 0;
	else if (keycode == S || keycode == DOWN)
		data->movements.down = 0;
	else if (keycode == RIGHT)
		data->movements.right = 0;
	else if (keycode == LEFT)
		data->movements.left = 0;
	else if (keycode == ESC)
		ft_close(n_data);
	else if (keycode == SHIFT)
		data->mobility.move_speed_add = 1;
	else
		ft_other_keys_rlease(keycode, data);
	return (1);
}
