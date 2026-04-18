/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_t_word_arr.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:15:09 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 18:24:10 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**expand_word_arr(t_word **words, t_minishell *sh)
{
	char	**expanded;
	char	**tmp;
	char	**result;
	int		i;

	if (!words)
		return (NULL);
	i = 0;
	result = NULL;
	while (words[i])
	{
		expanded = expand_one_word_to_arr(words[i], sh);
		if (!expanded)
			return(free_str_arr(result), NULL);
		tmp = ft_arrmerge(result, expanded);
		if(!tmp)
			return(free_str_arr(expanded), free_str_arr(result), NULL);
		result = tmp;
		i++;
	}
	return (result);
}

char	**expand_one_word_to_arr(t_word *word, t_minishell *sh)
{
	char	**word_cmd;
	char	*expanded;

	word_cmd = NULL;
	if(!word || !word->value)
		return(NULL);
	if (word->quote_type == NONE)
		return (expand_unquoted_to_arr(word->value, sh));
	else if (word->quote_type == SINGLE)
		expanded = expand_single_quote(word->value, sh);
	else if (word->quote_type == DOUBLE)
		expanded = expand_double_quote(word->value, sh);
	else if (word->quote_type == MIXED)
		expanded = expand_mixed_quotes(word->value, sh);
	if (!expanded)
		return(NULL);
	word_cmd = ft_arradd(word_cmd, expanded);
	if (!word_cmd)
		return(free(expanded), NULL);
	return (word_cmd);
}

