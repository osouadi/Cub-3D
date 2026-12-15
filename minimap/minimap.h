/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:13:16 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 15:23:59 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIMAP_H
# define MINIMAP_H

# include "../parsing/parsing.h"

# define WALL_COLOR 0xFFFF00
# define C_DOOR_COLOR 0xFF0000
# define O_DOOR_COLOR 0x00FF00
# define UNDISCOVERD_COLOR 0xCBCBCB
# define PLAYER_COLOR 0xff0000
# define MINIMAP_BLOCK_CONSTANT 3072

void	ft_draw_minimap(t_data *data, size_t x, size_t y);
void	ft_draw_player(t_data *data, size_t x, size_t y);
void	ft_draw_full_map(t_data *data);

#endif