/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:06:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/27 16:21:21 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	var_name_len(char *src)
{
	int	len;

	len = 0;
	while (src[len] && (ft_isalnum(src[len]) || src[len] == '_'))
		len++;
	return (len);
}

static char	*handle_invalid_dollar(char *result, char c, t_minishell *ms)
{
	char	*new_result;

	new_result = append_char_gc(result, DOLLAR_SIGN, ms);
	if (!new_result)
		return (NULL);
	return (append_char_gc(new_result, c, ms));
}

static char	*handle_dollar_expand(char *result, char *src, int *i, t_minishell *ms)
{
	char	*str_expand;
	char	*var_name;
	int		len;

	(*i)++;
	if (src[*i] == '\0')
		return (append_char_gc(result, DOLLAR_SIGN, ms));
	if (src[*i] == QUESTION_MARK)
		return (expand_question_mark(result, ms));
	len = var_name_len(src + *i);
	if (len == 0)
		return (handle_invalid_dollar(result, src[*i], ms));
	var_name = gc_substr(src + *i, 0, len, ms);
	if (!var_name)
		return (NULL);
	str_expand = NULL;
	get_env_val(&str_expand, var_name, ms);
	if (!str_expand || str_expand[0] == '\0')
		set_assign(&str_expand, var_name, ms);
	if (!str_expand)
		return (NULL);
	*i += (len - 1);
	return (append_str_gc(result, str_expand, ms));
}

char	*expand_dollar(char *src, t_minishell *ms)
{
	char	*result;
	char	*new_result;
	int		i;

	if (!src || !ms)
		return (NULL); // no need for these but keeping them to be safe
	result = gc_strdup(EMPTY_STR, ms);
	if (!result)
		return (NULL);
	i = 0;
	while (src[i])
	{
		if (src[i] == DOLLAR_SIGN)
			new_result = handle_dollar_expand(result, src, &i, ms);
		else
			new_result = append_char_gc(result, src[i], ms);
		if (!new_result)
			return (NULL);
		result = new_result;
		i++;
	}
	return (result);
}
