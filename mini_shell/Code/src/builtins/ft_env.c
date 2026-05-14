/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:36:45 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 17:03:25 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_env(t_minishell *ms)
{
	t_env	*node;
	char	*env_line;
	char	*tmp;

	node = ms->env_list;
	while (node)
	{
		if (node->is_set)
		{
			tmp = ft_strjoin(node->key, "=");
			if (!tmp)
				return (1);
			if (!node->value)
				env_line = ft_strjoin(tmp, "");
			else
				env_line = ft_strjoin(tmp, node->value);
			free(tmp);
			if (!env_line)
				return (1);
			ft_putendl_fd(env_line, 1);
			free(env_line);
		}
		node = node->next;
	}
	return (0);
}
