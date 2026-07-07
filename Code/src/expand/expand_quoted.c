/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quoted.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:33:47 by mhamedin          #+#    #+#             */
/*   Updated: 2026/06/08 12:35:48 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**expand_unquoted_no_glob(char *src, t_minishell *ms)
{
	char	*expanded;

	expanded = expand_parameter(src, ms);
	if (!expanded)
		return (NULL);
	return (gc_split(expanded, MS_SPACE, ms));
}

char	**expand_unquoted_to_arr(char *src, t_minishell *ms)
{
	char	**array;
	char	*expanded;

	expanded = expand_parameter(src, ms);
	if (!expanded || expanded[0] == NUL_CHAR)
		return (gc_calloc(1, sizeof(char *), ms));
	array = gc_split(expanded, MS_SPACE, ms);
	return (expand_glob_arr(array, ms));
}

char	*expand_single_quote(char *src, t_minishell *ms)
{
	return (remove_quote(src, SINGLE_QUOTE, ms));
}

char	*expand_double_quote(char *src, t_minishell *ms)
{
	char	*no_quotes;
	char	*expanded;

	no_quotes = remove_quote(src, DOUBLE_QUOTE, ms);
	if (!no_quotes)
		return (NULL);
	expanded = expand_parameter(no_quotes, ms);
	return (expanded);
}
