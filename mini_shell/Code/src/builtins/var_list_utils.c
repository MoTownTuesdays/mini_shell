/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_list_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 17:44:44 by jkis              #+#    #+#             */
/*   Updated: 2026/05/11 22:38:20 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
typedef struct s_var
{
	char			*name;
	char			*value;
	bool			is_exported;
	struct s_var	*next;
}	t_var;

typedef struct s_env
{
	char	*key;
	char	*value;
	t_env	*next;
}	t_env;
*/

#include "minishell.h"

int	add_local_var(t_minishell *ms, char *name, char *value)
{
	t_var	*new;

	new = malloc(sizeof(t_var));
	if (!new)
		return (1);
	new->name = ft_strdup(name);
	if (!new->name)
		return (free(new), 1);
	new->value = ft_strdup(value);
	if (!new->value)
	{
		free(new->name);
		free(new);
		return (1);
	}
	new->is_exported = false;
	new->next = NULL;
	if (!ms->var_assigns)
		ms->var_assigns = new;
	else
		ms->last_var->next = new;
	ms->last_var = new;
	return (0);
}

int	update_local_var(t_minishell *ms, char *name, char *new_value)
{
	t_var	*node;

	node = ms->var_assigns;
	while (node)
	{
		if (!ft_strcmp(node->name, name))
		{
			free(node->value);
			node->value = ft_strdup(new_value);
			if (!node->value)
				return (1);
			return (0);
		}
		node = node->next;
	}
	return (0);
}

int	remove_local_var(t_minishell *ms, char *name)
{
	t_var	*node;
	t_var	*prev;

	node = ms->var_assigns;
	prev = NULL;
	while (node)
	{
		if (!ft_strcmp(node->name, name))
		{
			if (prev)
				prev->next = node->next;
			else
				ms->var_assigns = node->next;
			if (ms->last_var == node)
				ms->last_var = prev;
			free(node->name);
			free(node->value);
			free(node);
			return (0);
		}
		prev = node;
		node = node->next;
	}
	return (1);
}

t_var	*find_local_var(t_minishell *ms, char *name)
{
	t_var	*node;

	node = ms->var_assigns;
	while (node)
	{
		if (ft_strcmp(node->name, name) == 0)
			return (node);
		node = node->next;
	}
	return (NULL);
}