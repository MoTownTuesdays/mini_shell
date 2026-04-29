/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:49:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/29 12:11:13 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expansion.h"

static t_exec_ast	*expand_pipeline_node(t_ast *parsed_input, t_minishell *sh);
static t_exec_ast	*expand_subshell_node(t_ast *parsed_input, t_minishell *sh);
static t_exec_ast	*expand_and_or_node(t_ast *parsed_input, t_minishell *sh,
						t_exec_ast_type type);

t_exec_ast	*sh_expand(t_ast *parsed_input, t_minishell *sh)
{
	t_exec_ast	*exec_node;

	if (!parsed_input)
		return (NULL);
	if (parsed_input->type == AST_CMD)
	{
		exec_node = gc_malloc(sizeof(t_exec_ast), sh);
		exec_node->type = EXEC_CMD;
		exec_node->cmd = expand_cmd(&parsed_input->cmd, sh);
		return (exec_node);
	}
	if (parsed_input->type == AST_PIPELINE)
		return (expand_pipeline_node(parsed_input, sh));
	if (parsed_input->type == AST_SUBSHELL)
		return (expand_subshell_node(parsed_input, sh));
	if (parsed_input->type == AST_AND)
		return (expand_and_or_node(parsed_input, sh, EXEC_AND));
	if (parsed_input->type == AST_OR)
		return (expand_and_or_node(parsed_input, sh, EXEC_OR));
	return (NULL);
}

static t_exec_ast	*expand_pipeline_node(t_ast *parsed_input, t_minishell *sh)
{
	t_exec_ast	*exec_node;
	int			i;

	exec_node = gc_malloc(sizeof(t_exec_ast), sh);
	exec_node->type = EXEC_PIPELINE;
	exec_node->pipeline.count = parsed_input->pipeline.count;
	exec_node->pipeline.items = gc_malloc(sizeof(t_exec_ast *)
			* parsed_input->pipeline.count, sh);
	i = 0;
	while (i < parsed_input->pipeline.count)
	{
		exec_node->pipeline.items[i] = sh_expand(
				parsed_input->pipeline.items[i], sh);
		if (!exec_node->pipeline.items[i])
			return (NULL);
		i++;
	}
	return (exec_node);
}

static t_exec_ast	*expand_subshell_node(t_ast *parsed_input, t_minishell *sh)
{
	t_exec_ast	*exec_node;

	exec_node = gc_malloc(sizeof(t_exec_ast), sh);
	exec_node->type = EXEC_SUBSHELL;
	exec_node->subshell.child = sh_expand(parsed_input->subshell.child, sh);
	if (!exec_node->subshell.child)
		return (NULL);
	exec_node->subshell.redirs = expand_redirs(
			parsed_input->subshell.redirs, sh);
	if (parsed_input->subshell.redirs && !exec_node->subshell.redirs)
		return (NULL);
	return (exec_node);
}

static t_exec_ast	*expand_and_or_node(t_ast *parsed_input, t_minishell *sh,
						t_exec_ast_type type)
{
	t_exec_ast	*exec_node;

	exec_node = gc_malloc(sizeof(t_exec_ast), sh);
	exec_node->type = type;
	exec_node->and_or.left = sh_expand(parsed_input->and_or.left, sh);
	if (!exec_node->and_or.left)
		return (NULL);
	exec_node->and_or.right = sh_expand(parsed_input->and_or.right, sh);
	if (!exec_node->and_or.right)
		return (NULL);
	return (exec_node);
}
