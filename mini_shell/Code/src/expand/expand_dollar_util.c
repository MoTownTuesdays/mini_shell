/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar_util.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 12:01:58 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/12 15:59:52 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*append_char_gc(char *dst, char c, t_minishell *ms)
{
	char	*new_str;
	int		len;

	len = 0;
	if (dst)
		len = ft_strlen(dst);
	new_str = gc_malloc(len + 2, ms);
	if (!new_str)
		return (NULL);
	if (dst)
		ft_strlcpy(new_str, dst, len + 1);
	new_str[len] = c;
	new_str[len + 1] = '\0';
	return (new_str);
}

char	*append_str_gc(char *dst, char *src, t_minishell *ms)
{
	char	*new_str;
	int		len_dst;
	int		len_src;

	len_dst = 0;
	len_src = 0;
	if (dst)
		len_dst = ft_strlen(dst);
	if (src)
		len_src = ft_strlen(src);
	new_str = gc_malloc(len_dst + len_src + 1, ms);
	if (!new_str)
		return (NULL);
	if (dst)
		ft_strlcpy(new_str, dst, len_dst + 1);
	else
		new_str[0] = '\0';
	if (src)
		ft_strlcpy(new_str + len_dst, src, len_src + 1);
	return (new_str);
}

void	get_env_val(char **str_expand, char *name, t_minishell *ms)
{
	t_env	*current;

	current = ms->env_list;
	while (current)
	{
		if (ft_strcmp(name, current->key) == 0)
		{
			*str_expand = gc_strdup(current->value, ms);
			return ;
		}
		current = current->next;
	}
}

void	set_assign(char **str_expand, char *src, t_minishell *ms)
{
	t_var	*current;

	current = ms->var_assigns;
	while (current)
	{
		if (ft_strcmp(src, current->name) == 0)
		{
			*str_expand = gc_strdup(current->value, ms);
			return ;
		}
		current = current->next;
	}
	*str_expand = gc_strdup(EMPTY_STR, ms);
}

char	*expand_question_mark(char *result, t_minishell *ms)
{
	char	*last_exit_status;
	char	*new_result;

	last_exit_status = ft_itoa(ms->last_exit_status);
	if (!last_exit_status)
		return (NULL);
	new_result = append_str_gc(result, last_exit_status, ms);
	//free(last_exit_status);
	return (new_result);
}
