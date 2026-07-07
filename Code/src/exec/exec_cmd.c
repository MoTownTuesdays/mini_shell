/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 17:46:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 21:03:44 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_exit_execve_error(char *path, t_minishell *ms);

int	exec_cmd(t_exec_cmd *cmd, t_minishell *ms)
{
	int	ret;

	if (!cmd)
		return (0);
	if (ms->in_child == true)
		return (exec_in_child(cmd, ms));
	else
		ret = exec_fork(cmd, ms);
	return (ret);
}

int	exec_fork(t_exec_cmd *cmd, t_minishell *ms)
{
	pid_t	pid;

	if (!cmd)
		return (0);
	if (!cmd->value || !cmd->value[0])
		return (handle_assigns(ms, cmd), 0);
	if (is_builtin(cmd) == true)
		return (exec_builtin_parent(cmd, ms));
	parent_signal();
	pid = fork();
	if (pid == -1)
		return (redir_error("fork"));
	if (pid == 0)
	{
		ms->in_child = true;
		child_signal();
		exec_in_child(cmd, ms);
	}
	return (wait_child(pid));
}

static void	exec_external(t_exec_cmd *cmd, t_minishell *ms)
{
	char	**envp;
	char	**paths;
	char	*abs_path;

	envp = handle_assigns(ms, cmd);
	if (ft_strchr(cmd->value[0], '/'))
	{
		execve(cmd->value[0], cmd->value, envp);
		ft_exit_execve_error(cmd->value[0], ms);
	}
	paths = get_paths(ms);
	abs_path = get_abs_path(cmd->value[0], paths, ms);
	if (!abs_path)
	{
		ms_error(EXECUTION_ERROR, cmd->value[0]);
		child_exit(127, ms);
	}
	execve(abs_path, cmd->value, envp);
	ft_exit_execve_error(abs_path, ms);
}

int	exec_in_child(t_exec_cmd *cmd, t_minishell *ms)
{
	if (handle_redirs(cmd->redirs) == 1)
		child_exit(1, ms);
	if (!cmd->value || !cmd->value[0])
		child_exit(0, ms);
	if (is_builtin(cmd) == true)
	{
		add_assigns_builtin(ms, cmd);
		child_exit(run_builtin(cmd, ms), ms);
	}
	exec_external(cmd, ms);
	return (1);
}

static void	ft_exit_execve_error(char *path, t_minishell *ms)
{
	ft_putstr_fd("minishell:", 2);
	perror(path);
	if (errno == EACCES || errno == EISDIR)
		child_exit(126, ms);
	if (errno == ENOENT)
		child_exit(127, ms);
	child_exit(1, ms);
}
