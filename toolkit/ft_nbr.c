/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_nbr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:11 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:12 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "toolkit.h"

char	*ft_atoi(char *str, long *nbr)
{
	size_t	t;
	long	s;

	t = 0;
	s = 1;
	while (*str == ' ')
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			s = -1;
		str++;
	}
	if (*str < '0' || *str > '9')
		return (NULL);
	while (*str >= '0' && *str <= '9')
	{
		if ((s == 1 && t > (9223372036854775807UL + '0' - *str) / 10UL)
			|| (s == -1 && t > (9223372036854775808UL + '0' - *str) / 10UL))
			return (NULL);
		t = t * 10 + *str - '0';
		str++;
	}
	return (*nbr = (long)t * s, str);
}
