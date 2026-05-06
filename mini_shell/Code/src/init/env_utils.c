/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:29:05 by jkis              #+#    #+#             */
/*   Updated: 2026/05/06 13:06:29 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	extract_env_var(char *env, char **key, char **value)
{
	char	*breakpoint;

	breakpoint = ft_strchr(env, '=');
	if (!breakpoint)
	{
		*key = ft_strdup(env);
		*value = NULL;
	}
	else
	{
		*key = ft_substr(env, 0, breakpoint - env);
		*value = ft_substr(env, breakpoint - env + 1, ft_strlen(env));
		if (!*value)
		{
			free(*key);
			return (1);
		}
	}
	if (*key == NULL)
		return (1);
	return (0);
}

t_env	*copy_env(t_minishell *ms, char **envp) //changed from int
{
	int		i;
	char	*key;
	char	*value;

	i = 0;
	while (envp[i])
	{
		if (extract_env_var(envp[i], &key, &value))
			return (NULL); //changed from return 1
		if (add_env_var(ms, key, value, 1) == 1)
		{
			free(key);
			free(value);
			return (NULL); //changed from return 1
		}
		free(key);
		free(value);
		i++;
	}
	return (ms->env_list);
}

int	add_env_var(t_minishell *ms, char *key, char *value, int is_set)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (1);
	new->key = ft_strdup(key);
	if (!new->key)
		return (free(new), 1);
	if (value)
	{
		new->value = ft_strdup(value);
		if (!new->value)
			return (free(new->key), free(new), 1);
	}
	else
		new->value = NULL;
	new->is_set = is_set;
	new->next = NULL;
	if (!ms->env_list)
		ms->env_list = new;
	else
		ms->last->next = new;
	ms->last = new;
	return (0);
}

int	update_env_var(t_minishell *ms, char *key, char *new_val) //should I have is_set here as well?
{
	t_env	*node;

	node = ms->env_list;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = ft_strdup(new_val);
			if (!node->value)
				return (1);
			node->is_set = 1; //added this line
			return (0);
		}
		node = node->next;
	}
	return (1);
}

int	remove_env_var(t_minishell *ms, char *key)
{
	t_env	*node;
	t_env	*prev;

	node = ms->env_list;
	prev = NULL;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			if (prev)
				prev->next = node->next;
			else
				ms->env_list = node->next;
			if (ms->last == node)
				ms->last = prev;
			free(node->key);
			free(node->value);
			free(node);
			return (0);
		}
		prev = node;
		node = node->next;
	}
	return (1);
}
