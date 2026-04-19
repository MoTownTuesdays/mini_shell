/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 14:33:15 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/19 20:46:02 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_free_split(char **strings, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(strings[i]);
		i++;
	}
	free(strings);
}

static	size_t	ft_word_count(char const *s, char c)
{
	size_t	count;

	if (!*s)
		return (0);
	count = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
			count++;
		while (*s && *s != c)
			s++;
	}
	return (count);
}

static char	*ft_split_word(char const **s, char c, char **strings, int i)
{
	size_t	len;
	char	*word;

	while (**s == c)
		(*s)++;
	len = 0;
	while ((*s)[len] && (*s)[len] != c)
		len++;
	word = ft_substr(*s, 0, len);
	if (!word)
	{
		ft_free_split(strings, i);
		return (NULL);
	}
	*s += len;
	return (word);
}

char	**ft_split(char const *s, char c)
{
	char	**strings;
	size_t	words;
	size_t	i;

	if (!s)
		return (NULL);
	words = ft_word_count(s, c);
	strings = malloc ((words + 1) * sizeof (char *));
	if (!strings)
		return (NULL);
	i = 0;
	while (i < words)
	{
		strings[i] = ft_split_word(&s, c, strings, i);
		if (!strings[i])
			return (NULL);
		i++;
	}
	strings[i] = NULL;
	return (strings);
}
