/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_mixed_quotes_str.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 19:40:04 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 20:01:15 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*expand_mixed_segment(char *segment, t_minishell *ms);

char	*expand_mixed_quotes_to_str(char *src, t_minishell *ms)
{
	char	*result;
	char	*segment;
	int		i;
	int		next_i;

	if (!src)
		return (NULL);
	result = gc_strdup(EMPTY_STR, ms);
	i = 0;
	while (result && src[i])
	{
		if (src[i] == SINGLE_QUOTE || src[i] == DOUBLE_QUOTE)
			next_i = find_quote_end(src, i, src[i]);
		else
			next_i = find_unquoted_end(src, i);
		segment = gc_substr(src, i, next_i - i, ms);
		if (!segment)
			return (NULL);
		result = append_str_gc(result, expand_mixed_segment(segment, ms), ms);
		//fprintf(stderr, "[MIXED STR] src='%s' i=%d next=%d segment='%s'\n", src, i, next_i, segment);
		i = next_i;
	}
	return (result);
}

static char	*expand_mixed_segment(char *segment, t_minishell *ms)
{
	if (segment[0] == SINGLE_QUOTE)
		return (expand_single_quote(segment, ms));
	if (segment[0] == DOUBLE_QUOTE)
		return (expand_double_quote(segment, ms));
	return (expand_parameter(segment, ms));
}
