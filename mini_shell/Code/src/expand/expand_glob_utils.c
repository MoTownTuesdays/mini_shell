/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_glob_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:25:45 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 19:48:49 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**sort_arr(char **arr)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (arr && arr[i])
	{
		j = i + 1;
		while (arr[j])
		{
			if (ft_strcmp(arr[i], arr[j]) > 0)
			{	
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
	return (arr);
}

bool	match_pattern(char *pattern, char *filename)
{
	if (*pattern == '\0')
		return (*filename == '\0');
	if (*pattern == GLOB)
	{
		while (*pattern == GLOB)
			pattern++;
		if (*pattern == '\0')
			return (true);
		while (*filename)
		{
			if (match_pattern(pattern, filename))
				return (true);
			filename++;
		}
		return (false);
	}
	if (*pattern == GLOB_MASK && *filename == GLOB)
		return (match_pattern(pattern + 1, filename + 1));
	if (*filename && *pattern == *filename)
		return (match_pattern (pattern + 1, filename + 1));
	return (false);
}

char	*mask_glob_stars(char *src, t_minishell *ms)
{
	char	*dst;
	int		i;

	if (!src)
		return (NULL);
	dst = gc_strdup(src, ms);
	i = 0;
	while (dst[i])
	{
		if (dst[i] == GLOB)
			dst[i] = GLOB_MASK;
		i++;
	}
	return (dst);
}

char	*restore_glob_mask(char *src, t_minishell *ms)
{
	char	*dst;
	int		i;

	if (!src)
		return (NULL);
	dst = gc_strdup(src, ms);
	i = 0;
	while (dst[i])
	{
		if (dst[i] == GLOB_MASK)
			dst[i] = GLOB;
		i++;
	}
	return (dst);
}

bool	has_glob(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == GLOB)
			return (true);
		i++;
	}
	return (false);
}