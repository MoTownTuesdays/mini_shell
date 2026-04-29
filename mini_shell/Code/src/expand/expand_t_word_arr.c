/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_t_word_arr.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:15:09 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/29 13:00:41 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expansion.h"

char	**expand_word_arr(t_word **words, t_minishell *ms)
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
		expanded = expand_one_word_to_arr(words[i], ms);
		if (!expanded)
			return(free_str_arr(result), NULL);
		tmp = ft_arrmerge(result, expanded);
		if(!tmp)
			return(free_str_arr(expanded), free_str_arr(result), NULL);
		result = tmp;
		i++;
	}
	//free_str_arr(tmp);
	return (result);
}

char	**expand_one_word_to_arr(t_word *word, t_minishell *ms)
{
	char	**word_cmd;
	char	*expanded;

	word_cmd = NULL;
	expanded = NULL;
	if(!word || !word->value)
		return(NULL);
	if (word->quote_type == NONE)
		return (expand_unquoted_to_arr(word->value, ms));
	else if (word->quote_type == SINGLE)
		expanded = expand_single_quote(word->value, ms);
	else if (word->quote_type == DOUBLE)
		expanded = expand_double_quote(word->value, ms);
	else if (word->quote_type == MIXED)
		expanded = expand_mixed_quotes(word->value, ms);
	if (!expanded)
		return(NULL);
	word_cmd = ft_arradd(word_cmd, expanded);
	if (!word_cmd)
		return(free(expanded), NULL);
	return (word_cmd);
}

char	*expand_word_to_str(t_word *word, t_minishell *ms)
{
	char	*expanded;

	if (!word || !word->value)
		return (NULL);
	expanded = NULL;
	if (word->quote_type == NONE)
		expanded = expand_dollar(word->value, ms);
	else if (word->quote_type == SINGLE)
		expanded = expand_single_quote(word->value, ms);
	else if (word->quote_type == DOUBLE)
		expanded = expand_double_quote(word->value, ms);
	else if (word->quote_type == MIXED)
		expanded = expand_mixed_quotes(word->value, ms);
	return (expanded);
}

char	*expand_delimiter_to_str(t_word *word, t_minishell *ms)
{
	if (!word || !word->value)
		return (NULL);
	if (word->quote_type == NONE)
		return (gc_strdup(word->value, ms));
	if (word->quote_type == SINGLE)
		return (remove_quote(word->value, SINGLE, ms));
	if (word->quote_type == DOUBLE)
		return (remove_quote(word->value, DOUBLE, ms));
	if (word->quote_type == MIXED)
		return (remove_quotes_both(word->value, ms));
	return (NULL);
}
