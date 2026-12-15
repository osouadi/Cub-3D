/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:16 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:17 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "toolkit.h"

int	ft_strncmp(char *s1, char *s2, size_t size)
{
	size_t	i;

	i = 0;
	while (s1[i] && i < size && s1[i] == s2[i])
		i++;
	if (i == size)
		return (0);
	return (s1[i] - s2[i]);
}

void	ft_printf(int fd, char	*prompt, char **params)
{
	while (*prompt)
	{
		if (*prompt == '%' && *(prompt + 1) == 's')
		{
			write(fd, *params, ft_strlen(*params, 0));
			prompt++;
			params++;
		}
		else
			write(fd, prompt, 1);
		prompt++;
	}
}

int	ft_memset(void *str, int c, size_t n)
{
	size_t			i;
	unsigned char	*dest;

	i = 0;
	dest = (unsigned char *)str;
	while (i < n)
	{
		dest[i] = (unsigned char)c;
		i++;
	}
	return (1);
}
