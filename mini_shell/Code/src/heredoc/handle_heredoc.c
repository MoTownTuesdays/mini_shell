/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 13:06:29 by jkis              #+#    #+#             */
/*   Updated: 2026/05/16 16:03:30 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	read_heredoc(t_exec_redir *redir, int pipe_fd[2], t_minishell *ms)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (g_signal == SIGINT)
		{
			close(pipe_fd[0]);
			close(pipe_fd[1]);
			return (130);
		}
		if (!line)
		{
			heredoc_error(redir->delimiter);
			close(pipe_fd[1]);
			return (0);
		}
		//add_history(line);
		if (write_heredoc_line(redir, pipe_fd[1], line, ms))
		{
			close(pipe_fd[1]);
			return (0);
		}
	}
}

int	handle_heredoc_redirs(t_exec_redir *redir, t_minishell *ms)
{
	int	pipe_fd[2];
	int	ret;
	int	saved_stdin; // Added by Mo

	while (redir)
	{
		if (redir->type == R_HEREDOC)
		{
			if (pipe(pipe_fd) == -1)
				return (redir_error("pipe")); // MO Added : placed redir_error into return
			g_signal = 0;
			saved_stdin = dup(STDIN_FILENO); // MO Added
			heredoc_signal(); // Mo Added
			ret = read_heredoc(redir, pipe_fd, ms);
			dup2(saved_stdin, STDIN_FILENO); // Mo Added
			close(saved_stdin); // MO Added
			interactive_signal();
			if (ret != 0)
				return (ret);
			redir->heredoc_fd = pipe_fd[0];
		}
		redir = redir->next;
	}
	return (0);
}

int	handle_heredocs(t_exec_ast *node, t_minishell *ms)
{
	int	ret;

	if (!node)
		return (0);
	if (node->type == EXEC_CMD)
		return (handle_heredoc_redirs(node->cmd->redirs, ms)); // MO Added : placed inside return
	if (node->type == EXEC_SUBSHELL)
	{
		ret = handle_heredoc_redirs(node->subshell.redirs, ms);
		if (ret != 0)
			return (0);
		return (handle_heredocs(node->subshell.child, ms));
	}
	if (node->type == EXEC_AND || node->type == EXEC_OR)
	{
		ret = handle_heredocs(node->and_or.left, ms);
		if (ret != 0)
			return (0);
		return (handle_heredocs(node->and_or.right, ms));
	}
	if (node->type == EXEC_PIPELINE)
		return (handle_heredoc_pipeline(node, ms)); // MO Added : same as above
	return (0);
}
