/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_new_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:38:37 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/29 13:11:31 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "garbage_collector.h"

t_ast	*create_ast_node(t_ast_type type, t_minishell *ms)
{
	t_ast	*node;

	node = gc_malloc(sizeof(t_ast), ms);
	if (!node)
		return (NULL);
	node->type = type;
	ft_bzero(&node->cmd, sizeof(node->cmd));
	return (node);
}

t_ast	*ast_new_cmd(t_cmd	cmd, t_minishell *ms)
{
	t_ast	*node;

	node = create_ast_node(AST_CMD, ms);
	if (!node)
		return (NULL);
	node->cmd = cmd;
	return (node);
}

t_ast	*ast_new_subshell(t_ast *child, t_minishell *ms)
{
	t_ast	*node;

	node = create_ast_node(AST_SUBSHELL, ms);
	if (!node)
		return (NULL);
	node->subshell.child = child;
	node->subshell.child = NULL;
	return (node);
}

t_ast	*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right, t_minishell *ms)
{
	t_ast	*node;

	//if(type != AST_AND || type != AST_OR)
		//return (NULL);
	node = create_ast_node(type, ms);
	if (!node)
		return (NULL);
	node->and_or.left = left;
	node->and_or.right = right;
	return (node);
}

t_ast_redir	*ast_new_redir(t_redir_kind kind, t_word *value, t_minishell *ms)
{
	t_ast_redir	*node;

	if (!value)
		return (NULL);
	//if (kind != R_IN || kind != R_OUT ||
	//kind != R_APPEND || kind != R_HEREDOC)
		//return (NULL);
	node = gc_malloc(sizeof(t_ast_redir), ms);
	if (!node)
		return (NULL);
	node->type = kind;
	node->fd = -1;
	node->target = NULL;
	node->delimiter = NULL;
	node->heredoc_content = NULL;
	node->next = NULL;
	if (kind == R_HEREDOC)
		node->delimiter = value;
	else
		node->target = value;
	return (node);
}
