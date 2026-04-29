/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
<<<<<<< HEAD
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:29:05 by jkis              #+#    #+#             */
/*   Updated: 2026/04/27 16:25:30 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"
/*
typedef struct s_env {
	char			*key;
	char			*value;
	int				is_set;
	struct s_env	*next;
}	t_env;
*/
=======
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:29:05 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 12:17:50 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

>>>>>>> 3a81745f3288cd38f0d31e17fccd95a7a7b93015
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

int	copy_env(t_minishell *ms, char **envp)
{
	int		i;
	char	*key;
	char	*value;

	i = 0;
	while (envp[i])
	{
		if (extract_env_var(envp[i], &key, &value))
			return (1);
		if (add_env_var(ms, key, value, 1) == 1)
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
<<<<<<< HEAD
	if (!ms->env_list)
		ms->env_list = new;
=======
	if (!ms->env)
		ms->env = new;
>>>>>>> 3a81745f3288cd38f0d31e17fccd95a7a7b93015
	else
		ms->last->next = new;
	ms->last = new;
	return (0);
}

int	update_env_var(t_minishell *ms, char *key, char *new_val)
{
	t_env	*node;

<<<<<<< HEAD
	node = ms->env_list;
=======
	node = ms->env;
>>>>>>> 3a81745f3288cd38f0d31e17fccd95a7a7b93015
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

int	remove_env_var(t_minishell *ms, char *key)
{
	t_env	*node;
	t_env	*prev;

<<<<<<< HEAD
	node = ms->env_list;
=======
	node = ms->env;
>>>>>>> 3a81745f3288cd38f0d31e17fccd95a7a7b93015
	prev = NULL;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
		{
			if (prev)
				prev->next = node->next;
			else
<<<<<<< HEAD
				ms->env_list = node->next;
=======
				ms->env = node->next;
>>>>>>> 3a81745f3288cd38f0d31e17fccd95a7a7b93015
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
