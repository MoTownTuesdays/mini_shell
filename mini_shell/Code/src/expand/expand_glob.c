/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_glob.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 23:15:35 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 15:52:07 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	has_glob(char *str);
static bool	match_pattern(char *pattern, char *filename);

char	**expand_glob_arr(char **arr, t_minishell *ms)
{
	char	**result;
	char	**match;
	int		i;

	i = 0;
	while (arr && arr[i])
	{
		if (has_glob(arr[i]))
			match = glob_token(arr[i], ms);
		else
			match = NULL;
		if (match)
			result = gc_arrmerge(result, match, ms);
		else
			result = gc_arradd(result, restore_glob_mask(arr[i], ms), ms);
		i++;
	}
	return (result);
}

static bool	has_glob(char *str)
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

static bool	match_pattern(char *pattern, char *filename)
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

static char	**sort_arr(char **arr)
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
				tmp = arr[i]
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
	return (arr);
}