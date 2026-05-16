/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_glob.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 23:15:35 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 15:30:54 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**expand_glob_arr(char **arr, t_minishell *ms)
{
	char	**result;
	char	**match;
	int		i;

	i = 0;
	result = NULL;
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

char	*expand_glob_redir(char *target, t_minishell *ms)
{
	char	**matches;
	int		len;

	if (!target)
		return (NULL);
	if (!has_glob(target))
		return (target);
	matches = glob_token(target, ms);
	if (!matches)
		return (target);
	len = ft_arrlen(matches);
	if (len == 1)
		return (matches[0]);
	ms_error(EXPANSION_ERROR, target);
	ms->last_exit_status = 1;
	return (NULL);
}

char	**glob_token(char *pattern, t_minishell *ms)
{
	DIR				*dir;
	struct dirent	*entry;
	char			**result;

	if (!has_glob(pattern))
		return (NULL);
	dir = opendir("."); // opens current directory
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
