/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:31:42 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/14 14:00:47 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	ft_countsubs(char const *s, char c)
{
	size_t	count;
	int		in_str;

	count = 0;
	in_str = 0;
	while (*s)
	{
		if (*s != c && in_str == 0)
		{
			in_str = 1;
			count++;
		}
		else if (*s == c)
			in_str = 0;
		s++;
	}
	return (count);
}

static char const	*skip_delim(char const *s, char c)
{
	while (*s == c && *s)
		s++;
	return (s);
}

static size_t	sub_len(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	return (len);
}

char	**gc_split(char const *s, char c, t_minishell *ms)
{
	char	**split;
	size_t	len;
	int		i;

	if (!s)
		return (NULL);
	split = (char **)gc_malloc(sizeof(char *) * (ft_countsubs(s, c) + 1), ms);
	if (!split)
		return (NULL);
	i = 0;
	while (*s)
	{
		s = skip_delim(s, c);
		if (*s)
		{
			len = sub_len(s, c);
			split[i] = gc_substr(s, 0, len, ms);
			if (!split[i])
				return (NULL);
			i++;
			s += len;
		}
	}
	split[i] = NULL;
	return (split);
}
