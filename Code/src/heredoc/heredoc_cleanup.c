/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_cleanup.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 16:15:10 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:21:20 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	close_redir_heredocs(t_exec_redir *redir);

void	close_heredoc_fds(t_exec_ast *node)
{
	int	i;

	if (!node)
		return ;
	if (node->type == EXEC_CMD && node->cmd)
		close_redir_heredocs(node->cmd->redirs);
	else if (node->type == EXEC_SUBSHELL)
	{
		close_redir_heredocs(node->s_subshell.redirs);
		close_heredoc_fds(node->s_subshell.child);
	}
	else if (node->type == EXEC_PIPELINE)
	{
		i = 0;
		while (i < node->s_pipeline.count)
			close_heredoc_fds(node->s_pipeline.items[i++]);
	}
	else if (node->type == EXEC_AND || node->type == EXEC_OR)
	{
		close_heredoc_fds(node->s_and_or.left);
		close_heredoc_fds(node->s_and_or.right);
	}
}

static void	close_redir_heredocs(t_exec_redir *redir)
{
	while (redir)
	{
		if (redir->type == R_HEREDOC && redir->heredoc_fd >= 0)
		{
			close(redir->heredoc_fd);
			redir->heredoc_fd = -1;
		}
		redir = redir->next;
	}
}
