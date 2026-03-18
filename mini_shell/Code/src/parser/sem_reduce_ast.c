/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_ast.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 12:24:25 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/18 13:25:29 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

t_semval	reduce_and_or(t_semval *rhs, int pop_count)
{
	t_ast	*node;

	if(pop_count == 1)
		return(sem_ast(PM_AND_OR, rhs[0].ast));
	if(pop_count == 3)
	{
		if(rhs[1].symbol == PM_AND_IF)
			node = ast_new_binary(AST_AND, rhs[0].ast, rhs[2].ast);
		if(rhs[1].symbol == PM_OR_IF)
			node = ast_new_binary(AST_OR, rhs[0].ast, rhs[2].ast);
		if(!node)
			return(sem_none());
		else
			return(sem_none());
		return(sem_ast(PM_AND_IF, node));
	}
	return(sem_none());
}

t_semval	reduce_pipe_sequence(t_semval *rhs, int pop_count)
{
	t_ast	*node;

	if(pop_count == 1)
		return(sem_ast(PM_PIPE_SEQUENCE, rhs[0].ast));
	if(pop_count == 3)
	{
		if(rhs[1].symbol == PM_PIPE)
			node = ast_new_pipeline(rhs[0].ast, rhs[2].ast);
		if(!node)
			return(sem_none());
		else
			return(sem_none());
		return(sem_ast(PM_PIPE_SEQUENCE, node));
	}
	return(sem_none());
}
t_semval	reduce_subshell(t_semval *rhs, int pop_count)
{
	t_ast	*node;

	if(pop_count == 3)
	{
		if(rhs[0].symbol == PM_L_PAREN && rhs[2].symbol == PM_R_PAREN)
			node = ast_new_subshell(rhs[1].ast);
		if(!node)
			return(sem_none());
		else
			return(sem_none());
		return(sem_ast(PM_SUBSHELL, node));
	}
	return(sem_none());
}

t_semval	reduce_command(t_semval *rhs, int pop_count)
{
	if(pop_count == 1)
		return(sem_ast(PM_COMMAND, rhs[0].ast));
	if(pop_count == 2)
	{
		rhs[0].ast->subshell.redirs = rhs[1].redir;
		return(sem_ast(PM_COMMAND, rhs[0].ast));
	}
	return(sem_none());
}
t_semval	reduce_simple_command(t_semval *rhs, int pop_count)
{
	t_cmd	cmd;
	t_ast	*node;

	cmd.assign == NULL;
	cmd.redirs == NULL;
	cmd.cmd_argv == NULL;

	if(pop_count == 1)
	{
		if(rhs[0].symbol == PM_CMD_PREFIX)
		{
			cmd.assign = rhs[0].cmd_build.assign;
			cmd.redirs = rhs[0].cmd_build.redirs;
		}
		else if (rhs[0].symbol == PM_CMD_NAME)
			cmd.cmd_argv = ft_arradd(NULL, rhs[0].word);
		else
			return(sem_none());
	}
	else if(pop_count == 2)
	{
		if (rhs[0].symbol == PM_CMD_PREFIX && rhs[1].symbol == PM_CMD_WORD)
		{
			cmd.assign = rhs[0].cmd_build.assign;
			cmd.redirs = rhs[0].cmd_build.redirs;
			cmd.cmd_argv = ft_arradd(NULL, rhs[1].word);
		}
		else if (rhs[0].symbol == PM_CMD_NAME && rhs[1].symbol == PM_CMD_SUFFIX)
		{
			cmd.cmd_argv = ft_arradd(NULL, rhs[0].word);
			cmd.cmd_argv = ft_arrmerge(cmd.cmd_argv, rhs[1].cmd_build.cmd_argv);
			cmd.redirs = rhs[1].cmd_build.redirs;
		}
		else
			return(sem_none());
	}
	else if(pop_count == 3)
	{
		if(rhs[0].symbol != PM_CMD_PREFIX ||
			rhs[1].symbol != PM_CMD_WORD ||
			rhs[2].symbol != PM_CMD_SUFFIX )
			return(sem_none());
		cmd.assign = rhs[0].cmd_build.assign;
		cmd.redirs = rhs[0].cmd_build.redirs;
		cmd.cmd_argv = ft_arradd(NULL, rhs[1].word);
		cmd.cmd_argv = ft_arrmerge(cmd.cmd_argv, rhs[1].cmd_build.cmd_argv);
		if(!cmd.assign)
			cmd.assign = rhs[2].cmd_build.redirs;
		else if (rhs[2].cmd_build.assign)
			redir_add_back(cmd.redirs, rhs[2].cmd_build.redirs);
	}
	else
		return(sem_none());
	node = ast_new_cmd(cmd);
	if(!node)
		return (sem_none());
	return(sem_ast(PM_SIMPLE_COMMAND, node));
}
