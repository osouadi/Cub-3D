/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_move_mouse.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:21 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:05:02 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "head_cub3D.h"

static void	ft_tracking_mose(int x, t_data *data, int last_x)
{
	int	add;

	add = 0;
	if (x > last_x)
	{
		add = x - last_x;
		if (add > 50)
			data->mobility.rotation_speed_add = add;
		data->movements.right = 1;
		data->movements.left = 0;
		data->mobility.mouse_is_moving = 1;
	}
	if (x < last_x)
	{
		add = last_x - x;
		if (add > 50)
			data->mobility.rotation_speed_add = add;
		data->movements.left = 1;
		data->movements.right = 0;
		data->mobility.mouse_is_moving = 1;
	}
}

int	mouse_move(int x, int y, void *n_data)
{
	static int	last_x = -1;
	t_data		*data;

	data = (t_data *)n_data;
	if (x > WIDTH || x < 0 || y < 0 || y > HEIGHT)
		return (1);
	if (last_x == -1)
		last_x = x;
	else
		ft_tracking_mose(x, data, last_x);
	last_x = x;
	data->mobility.mouse_pos = last_x;
	return (1);
}
