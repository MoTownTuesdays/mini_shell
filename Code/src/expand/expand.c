/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:49:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:20:32 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_exec_ast	*expand_pipeline_node(t_ast *parsed_input, t_minishell *ms);
static t_exec_ast	*expand_subshell_node(t_ast *parsed_input, t_minishell *ms);
static t_exec_ast	*expand_and_or_node(t_ast *parsed_input, t_minishell *ms,
						t_exec_ast_type type);

t_exec_ast	*ms_expand(t_ast *parsed_input, t_minishell *ms)
{
	t_exec_ast	*exec_node;

	if (!parsed_input)
		return (NULL);
	if (parsed_input->type == AST_CMD)
	{
		exec_node = gc_malloc(sizeof(t_exec_ast), ms);
		if (!exec_node)
			return (NULL);
		exec_node->type = EXEC_CMD;
		exec_node->cmd = expand_cmd(&parsed_input->cmd, ms);
		if (!exec_node->cmd)
			return (NULL);
		return (exec_node);
	}
	if (parsed_input->type == AST_PIPELINE)
		return (expand_pipeline_node(parsed_input, ms));
	if (parsed_input->type == AST_SUBSHELL)
		return (expand_subshell_node(parsed_input, ms));
	if (parsed_input->type == AST_AND)
		return (expand_and_or_node(parsed_input, ms, EXEC_AND));
	if (parsed_input->type == AST_OR)
		return (expand_and_or_node(parsed_input, ms, EXEC_OR));
	return (NULL);
}

static t_exec_ast	*expand_pipeline_node(t_ast *parsed_input, t_minishell *ms)
{
	t_exec_ast	*exec_node;
	int			i;

	exec_node = gc_malloc(sizeof(t_exec_ast), ms);
	exec_node->type = EXEC_PIPELINE;
	exec_node->s_pipeline.count = parsed_input->s_pipeline.count;
	exec_node->s_pipeline.items = gc_malloc(sizeof(t_exec_ast *)
			* parsed_input->s_pipeline.count, ms);
	i = 0;
	while (i < parsed_input->s_pipeline.count)
	{
		exec_node->s_pipeline.items[i] = ms_expand(
				parsed_input->s_pipeline.items[i], ms);
		if (!exec_node->s_pipeline.items[i])
			return (NULL);
		i++;
	}
	return (exec_node);
}

static t_exec_ast	*expand_subshell_node(t_ast *parsed_input, t_minishell *ms)
{
	t_exec_ast	*exec_node;

	exec_node = gc_malloc(sizeof(t_exec_ast), ms);
	exec_node->type = EXEC_SUBSHELL;
	exec_node->s_subshell.child = ms_expand(parsed_input->s_subshell.child, ms);
	if (!exec_node->s_subshell.child)
		return (NULL);
	exec_node->s_subshell.redirs = expand_redirs
		(parsed_input->s_subshell.redirs, ms);
	if (parsed_input->s_subshell.redirs && !exec_node->s_subshell.redirs)
		return (NULL);
	return (exec_node);
}

static t_exec_ast	*expand_and_or_node(t_ast *parsed_input, t_minishell *ms,
						t_exec_ast_type type)
{
	t_exec_ast	*exec_node;

	exec_node = gc_malloc(sizeof(t_exec_ast), ms);
	exec_node->type = type;
	exec_node->s_and_or.left = ms_expand(parsed_input->s_and_or.left, ms);
	if (!exec_node->s_and_or.left)
		return (NULL);
	exec_node->s_and_or.right = ms_expand(parsed_input->s_and_or.right, ms);
	if (!exec_node->s_and_or.right)
		return (NULL);
	return (exec_node);
}
