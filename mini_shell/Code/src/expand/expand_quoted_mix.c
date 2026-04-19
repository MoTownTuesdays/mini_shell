/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quoted_mix.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 19:58:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/19 19:15:46 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	find_quote_end(char *src, int start, char quote)
{
	int	i;

	i = start + 1;
	while (src[i] && src[i] != quote)
		i++;
	if (src[i] == quote)
		i++;
	return (i);
}

static int	find_unquoted_end(char *src, int start)
{
	int	i;

	i = start;
	while (src[i] && src[i] != SINGLE_QUOTE && src[i] != DOUBLE_QUOTE)
		i++;
	return (i);
}

static char	*expand_segment(char *src, int start, int end,
				t_segment_type type, t_minishell *sh)
{
	char	*segment;
	char	*expanded;

	segment = gc_substr(src, start, end - start, sh);
	if (!segment)
		return (NULL);
	if (type == SEG_SINGLE)
		expanded = remove_quote(segment, SINGLE_QUOTE, sh);
	else if (type == SEG_DOUBLE)
		expanded = expand_double_quote(segment, sh);
	else
		expanded = expand_dollar(segment, sh);
	return (expanded);
}

static char	*get_next_part(char *src, int start, int *next_i, t_minishell *sh)
{
	if (src[start] == SINGLE_QUOTE)
	{
		*next_i = find_quote_end(src, start, SINGLE_QUOTE);
		return (expand_segment(src, start, *next_i, SEG_SINGLE, sh));
	}
	if (src[start] == DOUBLE_QUOTE)
	{
		*next_i = find_quote_end(src, start, DOUBLE_QUOTE);
		return (expand_segment(src, start, *next_i, SEG_DOUBLE, sh));
	}
	*next_i = find_unquoted_end(src, start);
	return (expand_segment(src, start, *next_i, SEG_UNQUOTED, sh));
}

char	*expand_mixed_quotes(char *src, t_minishell *sh)
{
	char	*result;
	char	*part;
	int		i;
	int		next_i;

	result = gc_strdup(EMPTY_STR, sh);
	if (!result)
		return (NULL);
	i = 0;
	while (src[i])
	{
		part = get_next_part(src, i, &next_i, sh);
		if (!part)
			return (NULL);
		result = append_str_gc(result, part, sh);
		if (!result)
			return (NULL);
		i = next_i;
	}
	return (result);
}

