/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_redirs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:47:10 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/04 12:25:08 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exec_redir	*new_exec_redir(t_ast_redir *ast_redir, t_minishell *sh)
{
	t_exec_redir	*redir;

	if (!ast_redir)
		return (NULL);
	redir = gc_malloc(sizeof(t_exec_redir), sh);
	if (!redir)
		return (NULL);
	redir->type = ast_redir->type;
	redir->fd = ast_redir->fd;
	redir->target = NULL;
	redir->delimiter = NULL;
	redir->is_delim_quoted = false;
	redir->heredoc_fd = -1;
	redir->next = NULL;
	if (ast_redir->target)
		redir->target = expand_word_to_str(ast_redir->target, sh);
	if (ast_redir->target && !redir->target)
		return (free(redir), NULL);
	if (ast_redir->delimiter)
		redir->delimiter = expand_word_to_str(ast_redir->delimiter, sh);
	if (ast_redir->delimiter && !redir->delimiter)
		return (free(redir->target), free(redir), NULL);
	if (ast_redir->delimiter && ast_redir->delimiter->quote_type != NONE)
		redir->is_delim_quoted = true;
	return (redir);
}
t_exec_redir	*init_exec_redirs(t_ast_redir *ast_redirs, t_minishell *sh)
{
	t_exec_redir	*head;
	t_exec_redir	*last;
	t_exec_redir	*new_node;

	head = NULL;
	last = NULL;
	while (ast_redirs)
	{
		new_node = new_exec_redir(ast_redirs, sh);
		if (!new_node)
			return (free_exec_redirs(head), NULL);
		if (!head)
			head = new_node;
		else
			last->next = new_node;
		last = new_node;
		ast_redirs = ast_redirs->next;
	}
	return (head);
}
