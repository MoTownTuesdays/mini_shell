/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:07 by jkis              #+#    #+#             */
/*   Updated: 2026/05/06 12:17:58 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_builtin(t_exec_cmd *cmd)
{
	char	*name;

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

int	exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms)
{
	int	saved_fd_in;
	int	saved_fd_out;
	int	status;

	saved_fd_in = dup(STDIN_FILENO);
	saved_fd_out = dup(STDOUT_FILENO);
	if (handle_redirs(cmd->redirs) == 1)
		return (1);
	status = run_builtin(cmd, ms);
	dup2(saved_fd_in, STDIN_FILENO);
	dup2(saved_fd_out, STDOUT_FILENO);
	close(saved_fd_in);
	close(saved_fd_out);
	return (status);
}
