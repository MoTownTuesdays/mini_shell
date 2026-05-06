/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_str_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 20:59:27 by jkis              #+#    #+#             */
/*   Updated: 2026/05/05 19:15:39 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "garbage_collector.h"
/*
typedef struct s_garbage {
	t_list	*allocs;
	t_list	*fds;
}	t_garbage;
*/
/* need a version of malloc that's flexible and also checks for malloc fails
 * if it doesn't fail, it should add a node to our list */

char	*gc_strdup(const char *s, t_minishell *ms)
{
	int		i;
	char	*cpy;

	cpy = gc_malloc(sizeof(char) * (ft_strlen(s) + 1), ms);
	if (!cpy)
		return (NULL);
	i = 0;
	while (s[i])
	{
		cpy[i] = s[i];
		i++;
	}
	cpy[i] = '\0';
	return (cpy);
}

char	*gc_substr(char const *s, unsigned int start, size_t len,
			t_minishell *ms)
{
	char		*substr;
	size_t		i;
	size_t		s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (s_len - start > len)
		s_len = len;
	else
		s_len -= start;
	substr = gc_malloc((s_len + 1) * sizeof(char), ms);
	if (!substr)
		return (NULL);
	i = 0;
	while (s[start + i] && i < len)
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

char	*gc_strndup(char *str, size_t n, t_minishell *ms)
{
	size_t	i;
	char	*res;

	res = gc_malloc(sizeof(char) * (n + 1), ms);
	i = 0;
	while (str[i] && i < n)
	{
		res[i] = str[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

char	*gc_strjoin(char const *s1, char const *s2, t_minishell *ms)
{
	size_t	len;
	char	*new_str;

	if (!s1 && !s2)
		return (gc_strdup("", ms));
	if (!s1)
		return (gc_strdup(s2, ms));
	if (!s2)
		return (gc_strdup(s1, ms));
	len = ft_strlen(s1) + ft_strlen(s2);
	new_str = gc_malloc(len + 1, ms);
	if (!new_str)
		return (NULL);
	ft_strcpy(new_str, s1);
	ft_strcpy(new_str + ft_strlen(s1), s2);
	return (new_str);
}
