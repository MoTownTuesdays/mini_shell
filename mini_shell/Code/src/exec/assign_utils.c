/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:36 by jkis              #+#    #+#             */
/*   Updated: 2026/04/22 17:48:16 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_assigns(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**updated;
	char	**new_var;
	int		i;

	i = 0;
	if (!cmd->value)
	{
		while (cmd->assigns[i])
		{
			new_var = gc_split(cmd->assigns[i], '=', ms);
			add_local_variable(ms, new_var[0], new_var[1]);
			i++;
		}
	}
	else
		return (handle_inline_assign(ms, cmd));
	return (ms->envp);
}

char	**handle_inline_assign(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**updated;
	char	**ret;
	int		i;
	int		j;

	updated = gc_malloc(sizeof(char *) * (get_str_count(ms->envp)
				+ get_str_count(cmd->assigns) + 1), ms);
	ret = updated;
	i = 0;
	while (ms->envp[i])
	{
		updated[i] = ms->envp[i];
		i++;
	}
	j = 0;
	while (cmd->assigns[j])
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

	envp = ms->envp;
	count = get_str_count(envp);
	copy = gc_malloc(sizeof(char *) * (count + 1));
	i = 0;
	while (envp[i])
	{
		copy[i] = ft_strdup(envp[i]);
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

int	get_str_count(char **arr)
{
	int	count;

	count = 0;
	while (arr[count])
		count++;
	return (count);
}
