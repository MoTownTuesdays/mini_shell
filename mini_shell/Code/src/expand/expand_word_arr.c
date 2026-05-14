/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word_arr.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:15:09 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 14:22:19 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	**expand_one_word_to_arr(t_word *word, t_minishell *ms);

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
		//fprintf(stderr, "\n[WORD_ARR] word[%d] value='%s' quote=%d\n", i, words[i]->value, words[i]->quote_type);
		expanded = expand_one_word_to_arr(words[i], ms);
		//debug_arr("expanded", expanded);
		if (!expanded)
			return(NULL);
		tmp = gc_arrmerge(result, expanded, ms);
		//debug_arr("result", result);
		if(!tmp)
			return(NULL);
		result = tmp;
		i++;
	}
	return (result);
}

static char **expand_one_word_to_arr(t_word *word, t_minishell *ms)
{
	if (!word || !word->value)
		return (NULL);
	if (word->quote_type == NONE)
		return (expand_unquoted_to_arr(word->value, ms));
	if (word->quote_type == SINGLE)
		return (gc_arradd(NULL, expand_single_quote(word->value, ms), ms));
	if (word->quote_type == DOUBLE)
		return (gc_arradd(NULL, expand_double_quote(word->value, ms), ms));
	if (word->quote_type == MIXED)
		return (expand_mixed_quotes(word->value, ms));
	return (NULL);
}


