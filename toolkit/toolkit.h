/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   toolkit.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:22 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:23 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOOLKIT_H
# define TOOLKIT_H

# include <unistd.h>
# include <stdlib.h>

# define BUFFER_SIZE 1024

size_t	ft_strlen(char *str, char c);
char	*ft_strchr(char *str, int c);
int		ft_strncmp(char *s1, char *s2, size_t size);
void	ft_strncpy(char *dest, char *src, size_t size);
int		ft_memset(void *str, int c, size_t n);
char	*ft_strndup(char *str, size_t size);
char	*ft_strnjoin(char *s1, char *s2, size_t s2_size);
int		ft_get_next_line(int fd, char **line);
void	ft_printf(int fd, char	*prompt, char **params);
char	*ft_atoi(char *str, long *nbr);
char	**ft_split(char *str, char c);
void	ft_free_string_array(char **string_array);

#endif