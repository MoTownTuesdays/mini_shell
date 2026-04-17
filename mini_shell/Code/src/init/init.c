/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:20:40 by jkis              #+#    #+#             */
/*   Updated: 2026/04/16 20:21:43 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"

int	get_shlvl(t_minishell *minishell, int *found)
{
	t_env	*node;

	node = minishell->env;
	while (node)
	{
		if (!ft_strcmp(node->key, "SHLVL"))
		{
			*found = 1;
			return (ft_atoi(node->value));
		}
		node = node->next;
	}
	*found = 0;
	return (0);
}

int	ft_shlvl(t_minishell *minishell)
{
	int		shlvl;
	int		found;
	char	*addable_shlvl;

	shlvl = get_shlvl(minishell, &found);
	if (!found)
		return (add_env_var(minishell, "SHLVL", "1"));
	if (shlvl < 0)
		return (update_env_var(minishell, "SHLVL", "0"));
	addable_shlvl = ft_itoa(shlvl + 1);
	if (!addable_shlvl)
		return (1);
	if (found == 0)
		add_env_var(minishell, "SHLVL", "1");
	if (update_env_var(minishell, "SHLVL", addable_shlvl))
	{
		free(addable_shlvl);
		return (1);
	}
	free(addable_shlvl);
	return (0);
}

void	ft_add_history(char *line)
{
	if (!line || !*line)
		return ;
	add_history(line);
}
