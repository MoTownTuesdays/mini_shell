/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 22:09:57 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:12:01 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_builtin(t_exec_cmd *cmd)
{
	char	*name;

	if (!cmd->value || !cmd->value[0])
		return (false);
	name = cmd->value[0];
	if (!ft_strcmp(name, "echo") || !ft_strcmp(name, "cd"))
		return (true);
	if (!ft_strcmp(name, "pwd") || !ft_strcmp(name, "export"))
		return (true);
	if (!ft_strcmp(name, "unset") || !ft_strcmp(name, "env"))
		return (true);
	if (!ft_strcmp(name, "exit"))
		return (true);
	return (false);
}

int	run_builtin(t_exec_cmd *cmd, t_minishell *ms)
{
	char	*name;

	name = cmd->value[0];
	if (!ft_strcmp(name, "echo"))
		return (ft_echo(ms, cmd->value));
	if (!ft_strcmp(name, "cd"))
		return (ft_cd(ms, cmd->value));
	if (!ft_strcmp(name, "pwd"))
		return (ft_pwd(ms));
	if (!ft_strcmp(name, "export"))
		return (ft_export(ms, cmd->value));
	if (!ft_strcmp(name, "unset"))
		return (ft_unset(ms, cmd->value));
	if (!ft_strcmp(name, "env"))
		return (ft_env(ms));
	if (!ft_strcmp(name, "exit"))
		return (ft_exit(ms, cmd->value));
	return (1);
}

void	add_assigns_builtin(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**assign;
	int		i;

	i = 0;
	while (cmd->assigns && cmd->assigns[i])
	{
		assign = gc_split(cmd->assigns[i], '=', ms);
		add_env_var(ms, assign[0], assign[1], 1);
		i++;
	}
}

void	remove_assigns_builtin(t_minishell *ms, t_exec_cmd *cmd)
{
	char	**assign;
	int		i;

	i = 0;
	while (cmd->assigns && cmd->assigns[i])
	{
		assign = gc_split(cmd->assigns[i], '=', ms);
		remove_env_var(ms, assign[0]);
		i++;
	}
}
