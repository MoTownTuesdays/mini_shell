/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_mixed_quotes.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 19:58:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/14 20:40:12 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	**get_next_part(char *src, int start, int *next_i,
				t_minishell *ms);
static char	**join_part(char **result, char **part, t_minishell *ms);

char	**expand_mixed_quotes(char *src, t_minishell *ms)
{
	char	**result;
	char	**part;
	int		i;
	int		next_i;

	result = NULL;
	i = 0;
	while (src[i])
	{
		part = get_next_part(src, i, &next_i, ms);
		//fprintf(stderr, "[MIXED ARR] src='%s' i=%d next=%d\n", src, i, next_i);
		//debug_arr("mixed part", part);
		if (!part)
			return (NULL);
		result = join_part(result, part, ms);
		if (!result)
			return (NULL);
		i = next_i;
	}
	return (expand_glob_arr(result, ms));
}

static char **get_next_part(char *src, int start, int *next_i, t_minishell *ms)
{
	char	*segment;
	char	*glob_masked;

	if (src[start] == SINGLE_QUOTE || src[start] == DOUBLE_QUOTE)
	{
		*next_i = find_quote_end(src, start, src[start]);
		segment = gc_substr(src, start, *next_i - start, ms);
		if (src[start] == SINGLE_QUOTE)
		{
			glob_masked = mask_glob_stars(expand_single_quote(segment, ms), ms);
			return (gc_arradd(NULL, glob_masked, ms));
		}
		glob_masked = mask_glob_stars(expand_double_quote(segment, ms), ms);
		return (gc_arradd(NULL, glob_masked, ms));
	}
	*next_i = find_unquoted_end(src, start);
	segment = gc_substr(src, start, *next_i - start, ms);
	return (expand_unquoted_no_glob(segment, ms));
}

static char	**join_part(char **result, char **part, t_minishell *ms)
{
	char	*joined;
	int		len;
	int		i;

	if (!part || !part[0])
		return (result);
	if (!result)
		return (part);
	len = ft_arrlen(result);
	joined = append_str_gc(result[len - 1], part[0], ms);
	if (!joined)
		return (NULL);
	result[len - 1] = joined;
	i = 1;
	while (part[i])
	{
		result = gc_arradd(result, part[i], ms);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}
