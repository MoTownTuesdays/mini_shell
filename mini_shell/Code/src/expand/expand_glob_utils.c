/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_glob_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:25:45 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 15:52:14 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**glob_token(char *pattern, t_minishell *ms)
{
	DIR				*dir;
	struct dirent	*entry;
	char			**result;

	dir = opendir(".") // opens current directory
	if (!dir)
		return (NULL);
	result = NULL;
	entry = readdir(dir);
	while (entry)
	{
		if ((pattern[0] == DOT || entry->d_name[0] != DOT)
			&& match_pattern(pattern, entry->d_name))
			result = gc_arradd(result, gc_strdup(entry->d_name, ms), ms);
		entry = readdir(dir);
	}
	closedir(dir);
	return (sort_arr(result));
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