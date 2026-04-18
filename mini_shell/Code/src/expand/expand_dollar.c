/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:06:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 20:11:13 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_val(char *name, t_minishell *sh)
{
	t_env	*current;

	if (!name || !sh)
		return (ft_strdup(EMPTY_STR));
	if (name[0] == QUESTION_MARK && name[1] == '\0')
		return (ft_itoa(sh->last_status));
	current = sh->envp;
	while (current)
	{
		if (ft_strcmp(name, current->key) == 0)
		{
			if (current->value)
				return (ft_strdup(current->value));
			return (ft_strdup(EMPTY_STR));
		}
		current = current->next;
	}
	return (ft_strdup(EMPTY_STR));
}

void	set_assign(char **expanded, char *src, t_minishell *sh)
{
	t_var	*current;

	current = sh->var_assigns;
	while (current != NULL)
	{
		if (ft_strcmp(src, current->name) == 0)
		{
			if (current->value)
				*expanded = ft_strdup(current->value);
			else
				*expanded = ft_strdup(EMPTY_STR);
			return;
		}
		current = current->next;
	}
	*expanded = ft_strdup(EMPTY_STR);
}

char	*expand_dollar(char *src, t_minishell *sh)
// needs rewrite
{
	char	*expanded;
	int		i;

	i = 0;
	expanded = gc_malloc((ft_strlen(src) + 1) * sizeof(char), sh);
	if(!expanded)
		return(NULL);
	while(src[i])
	{
		if (src[i] == DOLLAR_SIGN)
			{
				i++;
				if(src[i] == '/0')
					break;
				else
					expanded = get_env_val(src + i + 1, sh);
				if (expanded == EMPTY_STR)
					set_assign(&expanded[i], src[i + 1], sh);
			}
		expanded[i] = src[i];
		i++;
	}
	return (expanded);
}
