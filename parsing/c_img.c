/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_img.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:29 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:27:58 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_destroy_img(void *mlx, t_img *img)
{
	if (img->texture_path)
		return (free(img->texture_path));
	mlx_destroy_image(mlx, img->img);
}

int	ft_check_texture_path(char *line, t_img *img)
{
	int	fd;

	while (*line == ' ')
		line++;
	if (*line == '\n' || !*line)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nempty identifier\n", NULL), 0);
	img->texture_path = ft_strndup(line, ft_strlen(line, 0) - 1);
	if (!img->texture_path)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nfailed allocation\n", NULL), 0);
	fd = open(img->texture_path, O_RDONLY | O_DIRECTORY);
	if (fd != -1)
		return (close(fd), ft_printf(2,
				"\e[31;1mError\e[0m\n%s: is a directory\n",
				&img->texture_path), 0);
	fd = open(img->texture_path, O_RDONLY);
	if (fd == -1)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\n%s: \
permission denied or file doesn't exist\n",
				&img->texture_path), 0);
	return (close(fd), 1);
}

int	ft_init_empty_img(void *mlx, t_img *img, size_t width, size_t height)
{
	int	g;

	img->img = mlx_new_image(mlx, width, height);
	if (!img->img)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nfailed to init an image\n", NULL), 0);
	img->addr = mlx_get_data_addr(img->img,
			&img->bits_per_pixel, &img->line_length, &g);
	img->texture_path = NULL;
	img->height = height;
	img->width = width;
	return (1);
}

int	ft_init_img(void *mlx, t_img *img, int isheaped)
{
	int	g;

	img->img = mlx_xpm_file_to_image(mlx,
			img->texture_path, &img->width, &img->height);
	if (!img->img)
		return (ft_printf(2,
				"\e[31;1mError\e[0m\nfailed to init the %s image\n",
				&img->texture_path), 0);
	img->addr = mlx_get_data_addr(img->img,
			&img->bits_per_pixel, &img->line_length, &g);
	if (isheaped)
		free(img->texture_path);
	img->texture_path = NULL;
	return (1);
}
