/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   head_cub3D.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <osouadi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:40 by osouadi           #+#    #+#             */
/*   Updated: 2025/08/09 10:11:29 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAD_CUB3D_H
# define HEAD_CUB3D_H

# include <math.h>
# include "../minimap/minimap.h"

# define FRIGHT 65363
# define FLEFT 65361
# define TOP 126
# define RIGHT 124
# define DOWN 125
# define LEFT 123
# define ESC 53
# define W 13
# define A 0
# define S 1
# define D 2
# define O 31
# define M 46
# define COMMAND 259
# define SHIFT 257
# define SPACE 49

void	ft_mv_up_down_map(t_data *data);
int		ft_check_wall_or_index(t_data *data, int y_v, int x_v, int j);
int		ft_change_position(t_data *data);
int		ft_it_is_wall(t_data *data, float new_x, float new_y);
int		ft_get_data_for_ray(t_data *data, float angle);
void	ft_mlx_pixel_put(t_data *data, int x, int y, int color);
float	ft_normalize(float angle);
int		ft_increment_first_cord_v(t_data *data,
			float *x_first, float *y_first, int j);
float	ft_is_faile(t_data *data, int j);
float	ft_special_angle(t_data *data, float x_first, float y_first, int j);
void	ft_git_first_cord_v(t_data *data,
			float *x_first, float *y_first, float angle_rad);
void	ft_git_steps_h(t_data *data,
			float *xstep, float *ystep, float angle_rad);
void	ft_git_steps_v(t_data *data,
			float *xstep, float *ystep, float angle_rad);
float	ft_git_size(t_data *data, float x_first, float y_first, int j);
int		key_release(int keycode, void *n_data);
int		key_press(int keycode, void *n_data);
int		ft_pinting(t_data *data, float wall_height, float start_tex, int x);
int		ft_rendering_walls(t_data *data, int i, int text_x);
int		ft_git_start_textures(t_data *data, int *start_tex, int i);
int		ft_close(void *n_data);
int		ft_start_my_line(t_data *data);
void	draw_line(t_data *data, float ray_angle, int i);
int		mouse_move(int x, int y, void *n_data);
float	ft_git_points(t_data *data, float angle_rad, int j);
int		ft_start_my_line(t_data *data);
void	ft_init_window(t_data *data, int i);
int		ft_start(t_data *data);
int		ft_memset(void *str, int c, size_t n);
int		mouse_move(int x, int y, void *n_data);
float	ft_normalize(float angle);
void	ft_redraw_map(t_data *data);

#endif
