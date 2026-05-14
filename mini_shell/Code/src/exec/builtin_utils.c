/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:07 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 20:54:30 by jkis             ###   ########.fr       */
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

int	exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms)
{
	int	saved_fd_in;
	int	saved_fd_out;
	int	status;

	//debug
	int i = 0;
    while (cmd->assigns && cmd->assigns[i])
        fprintf(stderr, "[ASSIGN] %s\n", cmd->assigns[i++]);
	//end
	saved_fd_in = dup(STDIN_FILENO);
	saved_fd_out = dup(STDOUT_FILENO);
	if (handle_redirs(cmd->redirs) == 1)
		return (1);
	add_assigns_builtin(ms, cmd);
	status = run_builtin(cmd, ms);
	remove_assigns_builtin(ms, cmd);
	dup2(saved_fd_in, STDIN_FILENO);
	dup2(saved_fd_out, STDOUT_FILENO);
	close(saved_fd_in);
	close(saved_fd_out);
	return (status);
}
