/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:47 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:23:22 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include <fcntl.h>
# include "../toolkit/toolkit.h"
# include <mlx.h>

# ifndef O_DIRECTORY
#  define O_DIRECTORY __O_DIRECTORY
# endif

# define WIDTH 1280
# define HEIGHT 720
# define SIZE 32
# define ESC_KEY 53

typedef enum e_identifiers
{
	NIL,
	NORTH,
	SOUTH,
	WEST,
	EAST,
	FLOOR,
	CEILING
}	t_identifiers;

typedef struct s_v_movements
{
	int		top;
	int		down;
	int		right;
	int		left;
	int		m_right;
	int		m_left;
	int		space;
}	t_v_movements;

typedef struct s_mobility
{
	float	rotation_angle;
	float	move_speed;
	float	move_speed_add;
	float	rotation_speed;
	float	rotation_speed_add;
	float	dir_x;
	float	dir_y;
	int		mouse_pos;
	int		mouse_is_moving;
	int		increment;
	int		decrement;
}	t_mobility;

typedef struct s_img
{
	char	*texture_path;
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		height;
	int		width;
}			t_img;

typedef struct s_player
{
	int		radius;
	int		open;
	float	x;
	float	y;
	int		is_ray_facing_down;
	int		is_ray_facing_up;
	int		is_ray_facing_right;
	int		is_ray_facing_left;
}					t_player;

typedef struct s_map
{
	t_img		no_texture;
	t_img		so_texture;
	t_img		we_texture;
	t_img		ea_texture;
	t_img		door;
	size_t		radius;
	int			width;
	int			height;
	int			f_color;
	int			c_color;
	char		**map_data;
	char		**minimap_data;
	int			camera_points[2];
	size_t		*map_sizes;
}			t_map;

typedef struct s_ray
{
	float	*arry_rays;
	float	*arry_angle;
	float	*x;
	float	*y;
	int		*hit_v;
	int		*is_door;
}	t_ray;

typedef struct s_data
{
	int				show_full_map;
	int				num_img;
	void			*mlx;
	void			*window;
	t_img			arry_img[2];
	t_img			*frames;
	t_img			img;
	t_map			map;
	t_ray			ray;
	t_player		player;
	t_mobility		mobility;
	t_v_movements	movements;
}			t_data;

void			ft_destroy_img(void *mlx, t_img *img);
int				ft_init_empty_img(void *mlx,
					t_img *img, size_t width, size_t height);
int				ft_init_img(void *mlx, t_img *img, int isheaped);

void			ft_destroy_map(void *mlx, t_map *map);
int				ft_get_map_data(int fd, t_map *map);
int				ft_check_existing_tiles(char c);
int				ft_check_valid_tile(char *row, size_t column);
t_identifiers	ft_check_identifier(char *str);
int				ft_set_file_identifiers(int fd, t_map *map);
void			ft_empty_minimap(char **minimap, size_t *map_sizes);
int				ft_check_texture_path(char *line, t_img *img);
int				ft_check_special_id(t_identifiers *id_array,
					t_identifiers id, size_t limit);
int				ft_check_map_viability(char **map, size_t *map_sizes);
void			ft_setup_map_data(t_map *map, t_player *player);

int				ft_init_map(int fd,
					t_map *map, t_player *player, t_mobility *mobility);
int				ft_set_map_data(char *file, t_data *data);

void			ft_init_player(void **player_mobility_pointers,
					float pos_cord[2], float vi_cord[2]);
int				ft_init_rays(t_ray *ray, size_t size);
int				ft_set_mlx_data(t_data *data);
void			ft_destroy_frames(void *mlx, t_img *frames, size_t size);
int				ft_load_all_sprites(t_data *data);
void			ft_destroy_data(t_data *data);

int				ft_isvalid_extention(char *str, char *ext);

#endif