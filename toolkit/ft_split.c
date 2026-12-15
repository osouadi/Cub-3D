/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 10:14:13 by ebabkran          #+#    #+#             */
/*   Updated: 2025/08/05 10:14:14 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "toolkit.h"

size_t	ft_stringlen(char *str, char c)
{
	size_t	i;
	size_t	count;
	int		isword;

	i = 0;
	count = 0;
	isword = 1;
	while (str[i])
	{
		if (str[i] == c)
			isword = 1;
		else if (isword && str[i] != c)
		{
			count++;
			isword = 0;
		}
		i++;
	}
	return (count);
}

void	ft_free_string_array(char **string_array)
{
	size_t	i;

	i = 0;
	while (string_array[i])
	{
		free(string_array[i]);
		i++;
	}
	free(string_array);
}

static int	ft_fill_char_array(char **words, char *str, char c, size_t nwords)
{
	size_t	i;
	size_t	j;
	size_t	word_size;

	i = 0;
	j = 0;
	while (i < nwords)
	{
		if (str[j] == c)
			j++;
		else
		{
			word_size = ft_strlen(&str[j], c);
			words[i] = ft_strndup(&str[j], word_size);
			if (!words[i])
				return (ft_free_string_array(words), 0);
			j += word_size;
			i++;
		}
	}
	return (words[i] = NULL, 1);
}

char	**ft_split(char *str, char c)
{
	size_t	nwords;
	char	**words;

	nwords = ft_stringlen(str, c);
	words = malloc((nwords + 1) * sizeof(char *));
	if (!words || !ft_fill_char_array(words, str, c, nwords))
		return (NULL);
	return (words);
}
