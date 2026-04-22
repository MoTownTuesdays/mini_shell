/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:44:34 by jkis              #+#    #+#             */
/*   Updated: 2026/04/22 11:44:56 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	handle_redirs(t_exec_cmd *cmd)
{
	while (cmd->redirs)
	{
		if (cmd->redirs->type == R_IN || cmd->redirs->type == R_HEREDOC)
		{
			if (handle_in_redir(cmd) == 1)
				return (1);
		}
		else if (cmd->redirs->type == R_OUT || cmd->redirs->type == R_APPEND)
		{
			if (handle_out_redir(cmd) == 1)
				return (1);
		}
		cmd->redirs = cmd->redirs->next;
	}
	return (0);
}

int	handle_in_redir(t_exec_cmd *cmd)
{
	int	fd_in;

	if (cmd->redirs->type == R_IN)
	{
		fd_in = open(cmd->redirs->target, O_RDONLY);
		if (fd_in < 0)
			return (redir_error(cmd->redirs->target));
		if (dup2(fd_in, STDIN_FILENO) == -1)
			return (redir_error("dup2"));
		close(fd_in);
	}
	else if (cmd->redirs->type == R_HEREDOC)
	{
		if (dup2(cmd->redirs->heredoc_fd, STDIN_FILENO) == -1)
			return (redir_error("dup2"));
		close(cmd->redirs->heredoc_fd);
	}
	return (0);
}

int	handle_out_redir(t_exec_cmd *cmd)
{
	int	fd_out;

	if (cmd->redirs->type == R_OUT)
	{
		fd_out = open(cmd->redirs->target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd_out < 0)
			return (redir_error(cmd->redirs->target));
		if (dup2(fd_out, STDOUT_FILENO) == -1)
			return (redir_error("dup2"));
		close(fd_out);
	}
	else if (cmd->redirs->type == R_APPEND)
	{
		fd_out = open(cmd->redirs->target, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd_out < 0)
			return (redir_error(cmd->redirs->target));
		if (dup2(fd_out, STDOUT_FILENO) == -1)
			return (redir_error("dup2"));
		close(fd_out);
	}
	return (0);
}

int	redir_error(char *issue)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(issue, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(strerror(errno), 2);
	return (1);
}
