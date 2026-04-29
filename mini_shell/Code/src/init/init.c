/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:20:40 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 13:08:56 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_shlvl(t_minishell *ms, int *found)
{
	t_env	*node;

	node = ms->env_list;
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

int	ft_shlvl(t_minishell *ms)
{
	int		shlvl;
	int		found;
	char	*addable_shlvl;

	shlvl = get_shlvl(ms, &found);
	if (!found)
		return (add_env_var(ms, "SHLVL", "1"));
	if (shlvl < 0)
		return (update_env_var(ms, "SHLVL", "0"));
	addable_shlvl = ft_itoa(shlvl + 1);
	if (!addable_shlvl)
		return (1);
	if (found == 0)
		add_env_var(ms, "SHLVL", "1");
	if (update_env_var(ms, "SHLVL", addable_shlvl))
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

int	init_ms(t_minishell *ms)
{
	
}