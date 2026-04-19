/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:29:05 by jkis              #+#    #+#             */
/*   Updated: 2026/04/17 17:29:16 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"

typedef struct s_env {
	char			*key;
	char			*value;
	int				is_set;
	struct s_env	*next;
}	t_env;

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

int	copy_env(t_minishell *minishell, char **envp)
{
	int		i;
	char	*key;
	char	*value;

	i = 0;
	while (envp[i])
	{
		if (extract_env_var(envp[i], &key, &value))
			return (1);
		if (add_env_var(minishell, key, value, 1) == 1)
		{
			free(key);
			free(value);
			return (1);
		}
		free(key);
		free(value);
		i++;
	}
	return (0);
}

int	add_env_var(t_minishell *minishell, char *key, char *value, int is_set)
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
	if (!minishell->env)
		minishell->env = new;
	else
		minishell->last->next = new;
	minishell->last = new;
	return (0);
}

int	update_env_var(t_minishell *minishell, char *key, char *new_val)
{
	t_env	*node;

	node = minishell->env;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = ft_strdup(new_val);
			if (!node->value)
				return (1);
			return (0);
		}
		node = node->next;
	}
	return (1); 
	/*maybe return (1) if a missing value returns an error */
}

int	remove_env_var(t_minishell *minishell, char *key)
{
	t_env	*node;
	t_env	*prev;

	node = minishell->env;
	prev = NULL;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			if (prev)
				prev->next = node->next;
			else
				minishell->env = node->next;
			if (minishell->last == node)
				minishell->last = prev;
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
