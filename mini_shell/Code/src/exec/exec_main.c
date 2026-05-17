/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:15:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:11:40 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	exec_parsed_binary(t_ast *ast, t_minishell *ms);
static int	exec_parsed_expanded(t_ast *ast, t_minishell *ms);

int	execution(t_ast *ast, t_minishell *ms)
{
	if (!ast)
		return (1);
	if (ast->type == AST_AND || ast->type == AST_OR)
		return (exec_parsed_binary(ast, ms));
	return (exec_parsed_expanded(ast, ms));
}

int	execute_node(t_exec_ast *node, t_minishell *ms)
{
	if (!node)
		return (FAIL);
	if (node->type == EXEC_CMD)
		return (exec_cmd(node->cmd, ms));
	if (node->type == EXEC_PIPELINE)
		return (exec_pipeline(node->s_pipeline.items,
				node->s_pipeline.count, ms));
	if (node->type == EXEC_SUBSHELL)
		return (exec_subshell(node->s_subshell.child,
				node->s_subshell.redirs, ms));
	if (node->type == EXEC_AND || node->type == EXEC_OR)
		return (exec_binary(node->s_and_or.left, node->s_and_or.right,
				node->type, ms));
	return (1);
}

static int	exec_parsed_binary(t_ast *ast, t_minishell *ms)
{
	int	status;

	status = execution(ast->s_and_or.left, ms);
	ms->last_exit_status = status;
	if (ast->type == AST_AND && status == SUCCESS)
		status = execution(ast->s_and_or.right, ms);
	else if (ast->type == AST_OR && status != SUCCESS)
		status = execution(ast->s_and_or.right, ms);
	return (status);
}

static int	exec_parsed_expanded(t_ast *ast, t_minishell *ms)
{
	t_exec_ast	*exec_ast;
	int			status;

	exec_ast = ms_expand(ast, ms);
	if (!exec_ast)
		return (2);
	status = handle_heredocs(exec_ast, ms);
	if (status != 0)
	{
		close_heredoc_fds(exec_ast);
		return (status);
	}
	status = execute_node(exec_ast, ms);
	close_heredoc_fds(exec_ast);
	return (status);
}
