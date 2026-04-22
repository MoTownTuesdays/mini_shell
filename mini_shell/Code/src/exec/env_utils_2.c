/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 13:48:00 by jkis              #+#    #+#             */
/*   Updated: 2026/04/20 13:48:11 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

char	**env_to_array(t_minishell *ms)
{
	t_env	*node;
	int		i;
	char	**arr;

	node = minishell->env;
	arr = malloc(sizeof(char *) * (get_node_count(ms) + 1));
	i = 0;
	while (node)
	{
		if (node->is_set)
		{
			arr[i] = node_to_str(node);
			i++;
		}
		node = node->next;
	}
	arr[i] = NULL;
	return (arr);
}

int	get_node_count(t_minishell *minishell)
{
	int		count;
	t_env	*node;

	count = 0;
	node = minishell->env;
	while (node)
	{
		if (node->is_set)
			count++;
		node = node->next;
	}
	return (count);
}

char	*node_to_str(t_env *node)
{
	char	*env_line;
	char	*tmp;

	tmp = ft_strjoin(node->key, "=");
	if (!tmp)
		exit(1);
	if (!node->value)
		env_line = ft_strjoin(tmp, "");
	else
		env_line = ft_strjoin(tmp, node->value);
	free(tmp);
	if (!env_line)
		exit(1);
	return (env_line);
}
