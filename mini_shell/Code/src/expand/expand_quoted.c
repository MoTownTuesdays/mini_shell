/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quoted.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:33:47 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/18 17:47:49 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**expand_unquoted_to_arr(char *src, t_minishell *sh)
{
	char	**array;
	char	*expanded;

	expanded = expand_dollar(src, sh);
	if (!expanded)
		return (NULL);
	array = gc_split(expanded, SPACE, sh);
	//free(expanded);
	return (array);
}
char	*expand_single_quote(char *src, t_minishell *sh)
{
	return(remove_quote(src, SINGLE_QUOTE, sh));
}
char	*expand_double_quote(char *src, t_minishell *sh)
{
	char	*no_quotes;
	char	*expanded;

	no_quotes = remove_quote(src, DOUBLE_QUOTE, sh);
	if (!no_quotes)
		return (NULL);
	expanded = expand_dollar(no_quotes, sh);
	//free(no_quotes);
	return (expanded);
}
