/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 11:16:20 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 11:16:21 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\n./cub3D	file.cub\n", NULL), 1);
	if (!ft_isvalid_extention(argv[1], "cub"))
		return (ft_printf(2,
				"\e[31;1mError\e[0m\n%s: is not a .cub file\n", &argv[1]), 1);
	data = (t_data){};
	data.num_img = 0;
	data.frames = (t_img []){{.texture_path = "assets/img-1.xpm"},
	{.texture_path = "assets/img-2.xpm"}, {.texture_path = "assets/img-3.xpm"},
	{.texture_path = "assets/img-4.xpm"}, {.texture_path = "assets/img-5.xpm"},
	{.texture_path = "assets/img-6.xpm"}, {.texture_path = "assets/img-7.xpm"},
	{.texture_path = "assets/img-8.xpm"}, {.texture_path = "assets/img-9.xpm"}};
	data.player = (t_player){};
	if (!ft_set_map_data(argv[1], &data))
		return (1);
	if (!ft_set_mlx_data(&data))
		return (1);
	if (!ft_start(&data))
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nFailed to start raycasting\n", NULL), 1);
	mlx_loop(data.mlx);
	return (0);
}
