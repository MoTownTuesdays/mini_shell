/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:36 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 22:35:05 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**handle_assigns(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**new_var;
	int		i;

	//debug
	if (!cmd->assigns || !cmd->assigns[0])
		return (ms->env_array);
	//end
	i = 0;
	if (!cmd->value)
	{
		while (cmd->assigns[i])
		{
			new_var = gc_split(cmd->assigns[i], '=', ms);
			add_local_var(ms, new_var[0], new_var[1]);
			i++;
		}
	}
	else
		return (handle_inline_assign(ms, cmd));
	return (ms->env_array);
}

char	**handle_inline_assign(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**updated;
	char	**ret;
	int		i;
	int		j;

	updated = gc_malloc(sizeof(char *) * (ft_arrlen(ms->env_array)
				+ ft_arrlen(cmd->assigns) + 1), ms);
	ret = updated;
	i = 0;
	while (ms->env_array[i])
	{
		updated[i] = ms->env_array[i];
		i++;
	}
	j = 0;
	while (cmd->assigns && cmd->assigns[j])
	{
		updated[i] = cmd->assigns[j];
		i++;
		j++;
	}
	updated[i] = NULL;
	return (ret);
}

char	**copy_env_array(t_minishell *ms)
{
	char	**envp;
	char	**copy;
	int		count;
	int		i;

	envp = ms->env_array;
	count = ft_arrlen(envp);
	copy = gc_malloc(sizeof(char *) * (count + 1), ms);
	i = 0;
	while (envp[i])
	{
		copy[i] = ft_strdup(envp[i]);
		i++;
	}
	copy[i] = NULL;
	return (copy);
}
