/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:07 by jkis              #+#    #+#             */
/*   Updated: 2026/05/17 17:12:32 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	is_exit_cmd(t_exec_cmd *cmd);
static int	exec_exit_parent(t_exec_cmd *cmd, t_minishell *ms);
static void	restore_stdio(int saved_fd_in, int saved_fd_out);

int	exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms)
{
	int	saved_fd_in;
	int	saved_fd_out;
	int	status;

	if (is_exit_cmd(cmd))
	// ADDED: avoid dup leak because exit never returns
		return (exec_exit_parent(cmd, ms));
	saved_fd_in = dup(STDIN_FILENO);
	saved_fd_out = dup(STDOUT_FILENO);
	if (handle_redirs(cmd->redirs) == 1)
		return (restore_stdio(saved_fd_in, saved_fd_out), 1);
	add_assigns_builtin(ms, cmd);
	status = run_builtin(cmd, ms);
	remove_assigns_builtin(ms, cmd);
	restore_stdio(saved_fd_in, saved_fd_out);
	return (status);
}

static bool	is_exit_cmd(t_exec_cmd *cmd)
{
	return (cmd && cmd->value && cmd->value[0]
		&& ft_strcmp(cmd->value[0], "exit") == 0);
}

static int	exec_exit_parent(t_exec_cmd *cmd, t_minishell *ms)
{
	if (handle_redirs(cmd->redirs) == 1)
		return (1);
	add_assigns_builtin(ms, cmd);
	return (run_builtin(cmd, ms));
}

static void	restore_stdio(int saved_fd_in, int saved_fd_out)
{
	dup2(saved_fd_in, STDIN_FILENO);
	dup2(saved_fd_out, STDOUT_FILENO);
	close(saved_fd_in);
	close(saved_fd_out);
}
