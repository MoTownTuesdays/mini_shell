/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_ast_s_cmd.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:18:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 16:31:59 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_cmd(t_cmd *cmd);
static int	fill_simple_cmd_one(t_cmd *cmd, t_semval *rhs, t_minishell *ms);
static int	fill_simple_cmd_two(t_cmd *cmd, t_semval *rhs, t_minishell *ms);
static int	fill_simple_cmd_three(t_cmd *cmd, t_semval *rhs, t_minishell *ms);


t_semval	reduce_simple_command(t_semval *rhs, int pop_count, t_minishell *ms)
{
	t_cmd	cmd;
	t_ast	*node;
	int		status;

	init_cmd(&cmd);
	if (pop_count == 1)
		status = fill_simple_cmd_one(&cmd, rhs, ms);
	else if (pop_count == 2)
		status = fill_simple_cmd_two(&cmd, rhs, ms);
	else if (pop_count == 3)
		status = fill_simple_cmd_three(&cmd, rhs, ms);
	else
		return (sem_none());
	if (status == FAIL)
		return (sem_none());
	node = ast_new_cmd(cmd, ms);
	if (!node)
		return (sem_none());
	return (sem_ast(PM_SIMPLE_COMMAND, node));
}

static void	init_cmd(t_cmd *cmd)
{
	cmd->assign = NULL;
	cmd->redirs = NULL;
	cmd->cmd_argv = NULL;
}

static int	fill_simple_cmd_one(t_cmd *cmd, t_semval *rhs, t_minishell *ms)
{
	t_word	*new_cmd_name;

	new_cmd_name = NULL;
	if (rhs[0].symbol == PM_CMD_PREFIX)
	{
		cmd->assign = rhs[0].cmd_build.assign;
		cmd->redirs = rhs[0].cmd_build.redirs;
		return (SUCCESS);
	}
	if (rhs[0].symbol == PM_CMD_NAME)
	{
		new_cmd_name = t_word_new(rhs[0].word, rhs[0].quote_type, ms);
		cmd->cmd_argv = t_word_arr_add(NULL, new_cmd_name, ms);
		if (!cmd->cmd_argv)
			return (FAIL);
		return (SUCCESS);
	}
	return (FAIL);
}

static int	fill_simple_cmd_two(t_cmd *cmd, t_semval *rhs, t_minishell *ms)
{
	if (rhs[0].symbol == PM_CMD_PREFIX && rhs[1].symbol == PM_CMD_WORD)
	{
		cmd->assign = rhs[0].cmd_build.assign;
		cmd->redirs = rhs[0].cmd_build.redirs;
		cmd->cmd_argv = t_word_arr_add(NULL,
				t_word_new(rhs[1].word, rhs[1].quote_type, ms), ms);
		if (!cmd->cmd_argv)
			return (FAIL);
		return (SUCCESS);
	}
	if (rhs[0].symbol == PM_CMD_NAME && rhs[1].symbol == PM_CMD_SUFFIX)
	{
		cmd->cmd_argv = t_word_arr_add(NULL,
				t_word_new(rhs[0].word, rhs[0].quote_type, ms), ms);
		if (!cmd->cmd_argv)
			return (FAIL);
		cmd->cmd_argv = t_word_arr_merge(cmd->cmd_argv,
				rhs[1].cmd_build.cmd_argv, ms);
		if (!cmd->cmd_argv)
			return (FAIL);
		cmd->redirs = rhs[1].cmd_build.redirs;
		return (SUCCESS);
	}
	return (FAIL);
}

static int	fill_simple_cmd_three(t_cmd *cmd, t_semval *rhs, t_minishell *ms)
{
	if (rhs[0].symbol != PM_CMD_PREFIX
		|| rhs[1].symbol != PM_CMD_WORD
		|| rhs[2].symbol != PM_CMD_SUFFIX)
		return (FAIL);
	cmd->assign = rhs[0].cmd_build.assign;
	cmd->redirs = rhs[0].cmd_build.redirs;
	cmd->cmd_argv = t_word_arr_add(NULL,
			t_word_new(rhs[1].word, rhs[1].quote_type, ms), ms);
	if (!cmd->cmd_argv)
		return (FAIL);
	cmd->cmd_argv = t_word_arr_merge(cmd->cmd_argv,
			rhs[2].cmd_build.cmd_argv, ms);
	if (!cmd->cmd_argv)
		return (FAIL);
	if (!cmd->redirs)
		cmd->redirs = rhs[2].cmd_build.redirs;
	else if (rhs[2].cmd_build.redirs)
		redir_add_back(&cmd->redirs, rhs[2].cmd_build.redirs);
	return (SUCCESS);
}

