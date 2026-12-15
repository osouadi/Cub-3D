/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:08 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:09 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "toolkit.h"

static int	ft_copy_and_free(char **line, char *holder, size_t size)
{
	char	*tmp;

	tmp = *line;
	*line = ft_strnjoin(tmp, holder, size);
	free(tmp);
	if (!*line)
		return (0);
	return (1);
}

static int	ft_store_rest(char **line, char *holder, char *nl, char **rest)
{
	if (!ft_copy_and_free(line, holder, nl - holder))
		return (free(*rest), *rest = NULL, 0);
	if (*nl)
	{
		*rest = ft_strndup(nl, ft_strlen(nl, 0));
		if (!*rest)
			return (0);
	}
	else
		*rest = NULL;
	return (1);
}

static	int	ft_read(int fd, char **line, char **rest)
{
	char	*holder;
	long	bytes;
	char	*nl;

	holder = malloc(BUFFER_SIZE + 1UL);
	if (!holder)
		return (0);
	while (1)
	{
		bytes = read(fd, holder, BUFFER_SIZE);
		if (bytes == -1)
			return (free(holder), free(*line), 0);
		if (!bytes)
			return (free(holder), 1);
		holder[bytes] = 0;
		nl = ft_strchr(holder, '\n');
		if (nl)
			break ;
		if (!ft_copy_and_free(line, holder, bytes))
			return (free(holder), 0);
	}
	if (!ft_store_rest(line, holder, nl + 1, rest))
		return (free(holder), free(*line), 0);
	return (free(holder), 1);
}

int	ft_get_next_line(int fd, char **line)
{
	static char	*rest;
	char		*nl;
	char		*tmp;

	if (fd < 0)
		return (free(rest), rest = NULL, 0);
	*line = NULL;
	if (rest)
	{
		nl = ft_strchr(rest, '\n');
		if (nl)
		{
			tmp = rest;
			if (!ft_store_rest(line, rest, nl + 1, &rest))
				return (0);
			return (free(tmp), 1);
		}
		*line = ft_strndup(rest, ft_strlen(rest, 0));
		(free(rest), rest = NULL);
		if (!*line)
			return (0);
	}
	return (ft_read(fd, line, &rest));
}
