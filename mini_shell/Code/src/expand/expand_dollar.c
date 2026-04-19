/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:06:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/18 19:15:46 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	get_env_val(char **str_expand, char *name, t_minishell *sh)
{
	t_env	*current;
	char	*last_exit_status;

	if (name[0] == QUESTION_MARK && name[1] == '\0')
	{
		last_exit_status = ft_itoa(sh->last_exit_status);
		*str_expand = gc_malloc(ft_strlen(last_exit_status) + 1, sh);
		ft_strcpy(*str_expand, last_exit_status);
		free(last_exit_status);
		return ;
	}
	current = sh->envp;
	while (current)
	{
		if (ft_strcmp(name, current->key) == 0)
		{
			*str_expand = gc_malloc(ft_strlen(current->value) + 1, sh); // assuming that value isn't null
			ft_strcpy(*str_expand, current->value);
			return ;
		}
		current = current->next;
	}
}

void	set_assign(char **str_expand, char *src, t_minishell *sh)
{
	t_var	*current;

	current = sh->var_assigns;
	while (current)
	{
		if (ft_strcmp(src, current->name) == 0)
		{
			*str_expand = gc_malloc(ft_strlen(current->value), sh);
			ft_strcpy(*str_expand, current->value);
			return ;
		}
		current = current->next;
	}
	*str_expand = gc_strdup(EMPTY_STR, sh);
}

char	*expand_dollar(char *src, t_minishell *sh)
{
	char	*str_expand;
	int		i;

	i = 0;
	str_expand = NULL;
	while(src[i])
	{
		if (src[i] == DOLLAR_SIGN)
		{
			i++;
			if(src[i] == '\0')
				str_expanded_to_dollar(&str_expand, src, sh);
			else
				get_env_val(&str_expand, src + i, sh);
			if (str_expand == EMPTY_STR)
				set_assign(&str_expand, src + i, sh);
		}
		else
		{
				
		}
		i++;
	}
	return (str_expand);
}
