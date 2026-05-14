/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:47:50 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 16:00:04 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_exec_redir	*new_expanded_redir(t_ast_redir *ast_redir,
						t_minishell *ms);
static char			*expand_word_to_str(t_word *word, t_minishell *ms);
static char			*expand_delimiter_to_str(t_word *word, t_minishell *ms);

t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *ms)
{
	t_ast_redir		*curr;
	t_exec_redir	*head;
	t_exec_redir	*last;
	t_exec_redir	*new_node;

	curr = ast_redirs;
	head = NULL;
	last = NULL;
	while (curr)
	{
		new_node = new_expanded_redir(curr, ms);
		if (!new_node)
			return (NULL);
		if (!head)
			head = new_node;
		else
			last->next = new_node;
		last = new_node;
		curr = curr->next;
	}
	return (head);
}

static t_exec_redir	*new_expanded_redir(t_ast_redir *ast_redir, t_minishell *ms)
{
	t_exec_redir	*redir;

	redir = gc_malloc(sizeof(t_exec_redir), ms);
	redir->type = ast_redir->type;
	redir->fd = ast_redir->fd;
	redir->target = NULL;
	redir->delimiter = NULL;
	redir->is_delim_quoted = false;
	redir->heredoc_fd = -1;
	redir->next = NULL;
	if (ast_redir->target)
		redir->target = expand_word_to_str(ast_redir->target, ms);
	if (ast_redir->target && !redir->target)
		return (NULL);
	if (ast_redir->delimiter)
		redir->delimiter = expand_delimiter_to_str(ast_redir->delimiter, ms);
	if (ast_redir->delimiter && !redir->delimiter)
		return (NULL);
	if (ast_redir->delimiter && ast_redir->delimiter->quote_type != NONE)
		redir->is_delim_quoted = true;
	return (redir);
}

static char	*expand_word_to_str(t_word *word, t_minishell *ms)
{
	char	*expanded;

	if (!word || !word->value)
		return (NULL);
	expanded = NULL;
	if (word->quote_type == NONE)
		expanded = expand_glob_redir(expand_parameter(word->value, ms), ms);
	else if (word->quote_type == SINGLE)
		expanded = expand_single_quote(word->value, ms);
	else if (word->quote_type == DOUBLE)
		expanded = expand_double_quote(word->value, ms);
	else if (word->quote_type == MIXED)
		expanded = expand_glob_redir(
					expand_mixed_quotes_to_str(word->value, ms), ms);
	return (expanded);
}


static char	*expand_delimiter_to_str(t_word *word, t_minishell *ms)
{
	if (!word || !word->value)
		return (NULL);
	if (word->quote_type == NONE)
		return (gc_strdup(word->value, ms));
	if (word->quote_type == SINGLE)
		return (remove_quote(word->value, SINGLE_QUOTE, ms));
	if (word->quote_type == DOUBLE)
		return (remove_quote(word->value, DOUBLE_QUOTE, ms));
	if (word->quote_type == MIXED)
		return (remove_quotes_both(word->value, ms));
	return (NULL);
}