/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quoted.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:33:47 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/27 16:21:21 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**expand_unquoted_to_arr(char *src, t_minishell *ms)
{
	char	**array;
	char	*expanded;

	expanded = expand_dollar(src, ms);
	if (!expanded)
		return (NULL);
	array = gc_split(expanded, SPACE, ms);
	return (array);
}
char	*expand_single_quote(char *src, t_minishell *ms)
{
	return(remove_quote(src, SINGLE_QUOTE, ms));
}
char	*expand_double_quote(char *src, t_minishell *ms)
{
	char	*no_quotes;
	char	*expanded;

	no_quotes = remove_quote(src, DOUBLE_QUOTE, ms);
	if (!no_quotes)
		return (NULL);
	expanded = expand_dollar(no_quotes, ms);
	return (expanded);
}
