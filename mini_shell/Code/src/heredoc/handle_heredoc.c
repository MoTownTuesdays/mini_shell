/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 13:06:29 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 23:44:15 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/*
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
			redir->heredoc_fd = -1;
			return (130);
		}
		if (!line)
		{
			heredoc_error(redir->delimiter);
			close(pipe_fd[1]);
			redir->heredoc_fd = -1;
			return (0);
		}
		if (write_heredoc_line(redir, pipe_fd[1], line, ms))
		{
			close(pipe_fd[1]);
			return (0);
		}
	}
}
*/

int	read_heredoc(t_exec_redir *redir, int pipe_fd[2], t_minishell *ms)
{
	char	*line;
	char	*delim_no_quote;
	char	*expanded_line;

	delim_no_quote = remove_quotes_both(redir->delimiter, ms);
	if (!delim_no_quote)
		return (1);
	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(STDIN_FILENO);
		if (g_signal == SIGINT)
		{
			free(line);
			close(pipe_fd[0]);
			close(pipe_fd[1]);
			redir->heredoc_fd = -1;
			return (130);
		}
		if (!line)
		{
			heredoc_error(redir->delimiter);
			close(pipe_fd[1]);
			redir->heredoc_fd = -1;
			return (0);
		}
		if (line[0] && line[ft_strlen(line) - 1] == '\n')
			line[ft_strlen(line) - 1] = '\0';
		if (ft_strcmp(delim_no_quote, line) == 0)
		{
			free(line);
			break ;
		}
		if (redir->is_delim_quoted == false)
		{
			expanded_line = expand_parameter(line, ms);
			if (!expanded_line)
				expanded_line = "";
			write(pipe_fd[1], expanded_line, ft_strlen(expanded_line));
		}
		else
			write(pipe_fd[1], line, ft_strlen(line));
		write(pipe_fd[1], "\n", 1);
		free(line);
	}
	close(pipe_fd[1]);
	return (0);
}

int	handle_heredoc_redirs(t_exec_redir *redir, t_minishell *ms)
{
	int	pipe_fd[2];
	int	ret;

	while (redir)
	{
		if (redir->type == R_HEREDOC)
		{
			if (pipe(pipe_fd) == -1)
				redir_error("pipe");
			g_signal = 0;
			heredoc_signal();
			ret = read_heredoc(redir, pipe_fd, ms);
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
		handle_heredoc_redirs(node->cmd->redirs, ms);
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
		handle_heredoc_pipeline(node, ms);
	return (0);
}
