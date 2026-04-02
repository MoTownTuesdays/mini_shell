/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_new_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:38:37 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/30 13:59:59 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_ast	*create_ast_node (t_ast_type type)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return(NULL);
	node->type =type;
	ft_bzero(&node->cmd, sizeof(node->cmd));		// see 1.
	return (node);
}

/*
	1. this is specific to unions since they share memeory space, zeroing one will zero all;
	same as initilizing them, initilizing one will inlizie others.
*/
t_ast	*ast_new_cmd (t_cmd	cmd)
{
	t_ast	*node;

	node = create_ast_node(AST_CMD);
	if(!node)
		return (NULL);
	node->cmd = cmd;
	return(node);
}

t_ast	*ast_new_pipeline(t_ast *left, t_ast *right)
{
	t_ast	*node;

	node = create_ast_node(AST_PIPELINE);
	if(!node)
		return (NULL);
	node->pipeline.items = malloc (sizeof(t_ast *) * 2);
	node->pipeline.items[0] = left;
	node->pipeline.items[1] = right;
	node->pipeline.count = 2;
	return(node);
}

/*
	although we have t_ast **items and int count int our struct for pipelines,
	we will use left and right nodes here since a pipe has left and right node then
	we will store the values in items[x] and it will make execution much easier I hope xD.
*/

t_ast	*ast_new_subshell(t_ast *child)
{
	t_ast	*node;

	node = create_ast_node(AST_SUBSHELL);
	if(!node)
		return(NULL);
	node->subshell.child = child;
	node->subshell.child = NULL;
	return (node);
}

t_ast	*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right)
{
	t_ast	*node;

	//if(type != AST_AND || type != AST_OR)
		//return (NULL);
	node = create_ast_node(type);
	if(!node)
		return(NULL);
	node->and_or.left = left;
	node->and_or.right = right;
	return(node);
}
t_ast_redir	*ast_new_redir(t_redir_kind kind, t_word *value)
{
	t_ast_redir	*node;

	if (!value)
		return (NULL);
	//if (kind != R_IN || kind != R_OUT || kind != R_APPEND || kind != R_HEREDOC)
		//return (NULL);
	node = malloc(sizeof(t_ast_redir));
	if (!node)
		return(NULL);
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
