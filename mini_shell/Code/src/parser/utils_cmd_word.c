/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_cmd_word.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 15:53:21 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/12 15:58:12 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_word	*t_word_new(char *value, t_quote_type quote_type, t_minishell *ms)
{
	t_word	*word;

	word = gc_malloc(sizeof(t_word), ms);
	if (!value)
		return (NULL);
	word->value = value;
	word->quote_type = quote_type;
	return (word);
}

int	t_word_arr_len(t_word **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return (0);
	while (arr[i])
		i++;
	return (i);
}

t_word	**t_word_arr_add(t_word **arr, t_word *word, t_minishell *ms)
{
	t_word	**new;
	int		len;
	int		i;

	if (!word)
		return (NULL);
	len = t_word_arr_len(arr);
	new = gc_malloc(sizeof(t_word *) * (len + 2), ms);
	i = 0;
	while (i < len)
	{
		new[i] = arr[i];
		i++;
	}
	new[i] = word;
	new[i + 1] = NULL;
	//free(arr);
	return (new);
}

t_word	**t_word_arr_merge(t_word **dst, t_word **src, t_minishell *ms)
{
	t_word	**new;
	int		i;
	int		j;

	if (!src)
		return (dst);
	new = gc_malloc(sizeof(t_word *)
			* (t_word_arr_len(dst) + t_word_arr_len(src) + 1), ms);
	i = 0;
	while (i < t_word_arr_len(dst))
	{
		new[i] = dst[i];
		i++;
	}
	j = 0;
	while (j < t_word_arr_len(src))
	{
		new[i + j] = src[j];
		j++;
	}
	new[i + j] = NULL;
	//free(dst);
	return (new);
}
