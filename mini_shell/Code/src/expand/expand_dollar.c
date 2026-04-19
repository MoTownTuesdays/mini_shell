/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:06:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/19 20:06:39 by mhamedin         ###   ########.fr       */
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

static char	*handle_invalid_dollar(char *result, char c, t_minishell *sh)
{
	char	*new_result;

	new_result = append_char_gc(result, DOLLAR_SIGN, sh);
	if (!new_result)
		return (NULL);
	return (append_char_gc(new_result, c, sh));
}

static char	*handle_dollar_expand(char *result, char *src, int *i, t_minishell *sh)
{
	char	*str_expand;
	char	*var_name;
	int		len;

	(*i)++;
	if (src[*i] == '\0')
		return (append_char_gc(result, DOLLAR_SIGN, sh));
	if (src[*i] == QUESTION_MARK)
		return (expand_question_mark(result, sh));
	len = var_name_len(src + *i);
	if (len == 0)
		return (handle_invalid_dollar(result, src[*i], sh));
	var_name = gc_substr(src + *i, 0, len, sh);
	if (!var_name)
		return (NULL);
	str_expand = NULL;
	get_env_val(&str_expand, var_name, sh);
	if (!str_expand || str_expand[0] == '\0')
		set_assign(&str_expand, var_name, sh);
	if (!str_expand)
		return (NULL);
	*i += (len - 1);
	return (append_str_gc(result, str_expand, sh));
}

char	*expand_dollar(char *src, t_minishell *sh)
{
	char	*result;
	char	*new_result;
	int		i;

	if (!src || !sh)
		return (NULL); // no need for these but keeping them to be safe
	result = gc_strdup(EMPTY_STR, sh);
	if (!result)
		return (NULL);
	i = 0;
	while (src[i])
	{
		if (src[i] == DOLLAR_SIGN)
			new_result = handle_dollar_expand(result, src, &i, sh);
		else
			new_result = append_char_gc(result, src[i], sh);
		if (!new_result)
			return (NULL);
		result = new_result;
		i++;
	}
	return (result);
}
