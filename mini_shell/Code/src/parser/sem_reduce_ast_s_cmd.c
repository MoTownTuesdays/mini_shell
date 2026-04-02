/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_ast_s_cmd.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:18:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/02 16:14:16 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_cmd(t_cmd *cmd)
{
	cmd->assign = NULL;
	cmd->redirs = NULL;
	cmd->cmd_argv = NULL;
}

static int	fill_simple_cmd_one(t_cmd *cmd, t_semval *rhs)
{
	if (rhs[0].symbol == PM_CMD_PREFIX)
	{
		cmd->assign = rhs[0].cmd_build.assign;
		cmd->redirs = rhs[0].cmd_build.redirs;
		return (SUCCESS);
	}
	if (rhs[0].symbol == PM_CMD_NAME)
	{
		cmd->cmd_argv = t_word_arr_add(NULL,
				t_word_new(rhs[0].word, rhs[0].quote_type));
		if (!cmd->cmd_argv)
			return (FAIL);
		return (SUCCESS);
	}
	return (FAIL);
}

static int	fill_simple_cmd_two(t_cmd *cmd, t_semval *rhs)
{
	if (rhs[0].symbol == PM_CMD_PREFIX && rhs[1].symbol == PM_CMD_WORD)
	{
		cmd->assign = rhs[0].cmd_build.assign;
		cmd->redirs = rhs[0].cmd_build.redirs;
		cmd->cmd_argv = t_word_arr_add(NULL,
				t_word_new(rhs[1].word, rhs[1].quote_type));
		if (!cmd->cmd_argv)
			return (FAIL);
		return (SUCCESS);
	}
	if (rhs[0].symbol == PM_CMD_NAME && rhs[1].symbol == PM_CMD_SUFFIX)
	{
		cmd->cmd_argv = t_word_arr_add(NULL,
				t_word_new(rhs[0].word, rhs[0].quote_type));
		if (!cmd->cmd_argv)
			return (FAIL);
		cmd->cmd_argv = t_word_arr_merge(cmd->cmd_argv,
				rhs[1].cmd_build.cmd_argv);
		if (!cmd->cmd_argv)
			return (FAIL);
		cmd->redirs = rhs[1].cmd_build.redirs;
		return (SUCCESS);
	}
	return (FAIL);
}

static int	fill_simple_cmd_three(t_cmd *cmd, t_semval *rhs)
{
	if (rhs[0].symbol != PM_CMD_PREFIX
		|| rhs[1].symbol != PM_CMD_WORD
		|| rhs[2].symbol != PM_CMD_SUFFIX)
		return (FAIL);
	cmd->assign = rhs[0].cmd_build.assign;
	cmd->redirs = rhs[0].cmd_build.redirs;
	cmd->cmd_argv = t_word_arr_add(NULL,
			t_word_new(rhs[1].word, rhs[1].quote_type));
	if (!cmd->cmd_argv)
		return (FAIL);
	cmd->cmd_argv = t_word_arr_merge(cmd->cmd_argv,
			rhs[2].cmd_build.cmd_argv);
	if (!cmd->cmd_argv)
		return (FAIL);
	if (!cmd->redirs)
		cmd->redirs = rhs[2].cmd_build.redirs;
	else if (rhs[2].cmd_build.redirs)
		redir_add_back(&cmd->redirs, rhs[2].cmd_build.redirs);
	return (SUCCESS);
}

t_semval	reduce_simple_command(t_semval *rhs, int pop_count)
{
	t_cmd	cmd;
	t_ast	*node;
	int		status;

	init_cmd(&cmd);
	if (pop_count == 1)
		status = fill_simple_cmd_one(&cmd, rhs);
	else if (pop_count == 2)
		status = fill_simple_cmd_two(&cmd, rhs);
	else if (pop_count == 3)
		status = fill_simple_cmd_three(&cmd, rhs);
	else
		return (sem_none());
	if (status == FAIL)
		return (sem_none());
	node = ast_new_cmd(cmd);
	if (!node)
		return (sem_none());
	return (sem_ast(PM_SIMPLE_COMMAND, node));
}
