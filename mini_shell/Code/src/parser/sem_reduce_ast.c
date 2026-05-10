/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_ast.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 12:24:25 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/10 21:45:49 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	reduce_and_or(t_semval *rhs, int pop_count, t_minishell *ms)
{
	t_ast	*node;

	if (pop_count == 1)
		return (sem_ast(PM_AND_OR, rhs[0].ast));
	if (pop_count == 3)
	{
		//fprintf(stderr, "[RED ANDOR] pop=%d lhs=%p op=%d rhs=%p\n", pop_count, rhs[0].ast, rhs[1].symbol, rhs[2].ast);
		if (rhs[1].symbol == PM_AND_IF)
			node = ast_new_binary(AST_AND, rhs[0].ast, rhs[2].ast, ms);
		else if (rhs[1].symbol == PM_OR_IF)
			node = ast_new_binary(AST_OR, rhs[0].ast, rhs[2].ast, ms);
		else
			return (sem_none());
		if (!node)
			return (sem_none());
		return (sem_ast(PM_AND_OR, node));
	}
	return (sem_none());
}

t_semval	reduce_pipe_sequence(t_semval *rhs, int pop_count, t_minishell *ms)
{
	t_ast	*node;

	if (pop_count == 1)
		return (sem_ast(PM_PIPE_SEQUENCE, rhs[0].ast));
	if (pop_count == 3)
	{
		if (rhs[1].symbol != PM_PIPE)
			return (sem_none());
		node = ast_new_pipeline(rhs[0].ast, rhs[2].ast, ms);
		if (!node)
			return (sem_none());
		return (sem_ast(PM_PIPE_SEQUENCE, node));
	}
	return (sem_none());
}

t_semval	reduce_subshell(t_semval *rhs, int pop_count, t_minishell *ms)
{
	t_ast	*node;

	if (pop_count == 3)
	{
		if (rhs[0].symbol != PM_L_PAREN || rhs[2].symbol != PM_R_PAREN)
			return (sem_none());
		node = ast_new_subshell(rhs[1].ast, ms);
		if (!node)
			return (sem_none());
		return (sem_ast(PM_SUBSHELL, node));
	}
	return (sem_none());
}

t_semval	reduce_command(t_semval *rhs, int pop_count)
{
	if (pop_count == 1)
		return (sem_ast(PM_COMMAND, rhs[0].ast));
	if (pop_count == 2)
	{
		rhs[0].ast->subshell.redirs = rhs[1].redir;
		return (sem_ast(PM_COMMAND, rhs[0].ast));
	}
	return (sem_none());
}
