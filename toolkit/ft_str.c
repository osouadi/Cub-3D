/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:19 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:20 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "toolkit.h"

size_t	ft_strlen(char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i] && str[i] != c)
		i++;
	return (i);
}

char	*ft_strchr(char *str, int c)
{
	while (*str)
	{
		if (*str == (char)c)
			return (str);
		str++;
	}
	return (NULL);
}

void	ft_strncpy(char *dest, char *src, size_t size)
{
	size_t	i;

	i = 0;
	while (src[i] && i < size)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = 0;
}

char	*ft_strndup(char *str, size_t size)
{
	char	*duplicate;

	if (!str)
		return (NULL);
	duplicate = malloc(size + 1);
	if (!duplicate)
		return (0);
	ft_strncpy(duplicate, str, size);
	return (duplicate);
}

char	*ft_strnjoin(char *s1, char *s2, size_t s2_size)
{
	char	*joined;
	size_t	s1_size;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strndup(s2, s2_size));
	if (!s2)
		return (ft_strndup(s1, ft_strlen(s1, 0)));
	s1_size = ft_strlen(s1, 0);
	joined = malloc(s1_size + s2_size + 1);
	if (!joined)
		return (NULL);
	ft_strncpy(joined, s1, s1_size);
	ft_strncpy(joined + s1_size, s2, s2_size);
	return (joined);
}
