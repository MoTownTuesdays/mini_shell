/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:44:34 by jkis              #+#    #+#             */
/*   Updated: 2026/05/16 14:50:22 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_redirs(t_exec_redir *redir)
{
	t_exec_redir	*current;

	current = redir;
	while (current)
	{
		if (current->type == R_IN || current->type == R_HEREDOC)
		{
			if (handle_in_redir(current) == 1)
				return (1);
		}
		else if (current->type == R_OUT || current->type == R_APPEND)
		{
			if (handle_out_redir(current) == 1)
				return (1);
		}
		current = current->next;
	}
	return (SUCCESS);
}

int	handle_in_redir(t_exec_redir *redir)
{
	int	fd_in;

	if (redir->type == R_IN)
	{
		fd_in = open(redir->target, O_RDONLY);
		if (fd_in < 0)
			return (redir_error(redir->target));
		if (dup2(fd_in, STDIN_FILENO) == -1)
		{
			close(fd_in);
			return (redir_error("dup2"));
		}
		close(fd_in);
	}
	else if (redir->type == R_HEREDOC)
	{
		if (dup2(redir->heredoc_fd, STDIN_FILENO) == -1)
			return (redir_error("dup2"));
		close(redir->heredoc_fd);
	}
	return (SUCCESS);
}

int	handle_out_redir(t_exec_redir *redir)
{
	int	fd_out;

	if (redir->type == R_OUT)
	{
		fd_out = open(redir->target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd_out < 0)
			return (redir_error(redir->target));
		if (dup2(fd_out, STDOUT_FILENO) == -1)
		{
			close(fd_out);
			return (redir_error("dup2"));
		}
		close(fd_out);
	}
	else if (redir->type == R_APPEND)
	{
		fd_out = open(redir->target, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd_out < 0)
			return (redir_error(redir->target));
		if (dup2(fd_out, STDOUT_FILENO) == -1)
		{
			close(fd_out);
			return (redir_error("dup2"));
		}
		close(fd_out);
	}
	return (SUCCESS);
}

int	redir_error(char *issue)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(issue, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(strerror(errno), 2);
	return (1);
}
