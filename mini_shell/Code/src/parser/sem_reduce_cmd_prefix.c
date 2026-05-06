/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_cmd_prefix.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 13:54:33 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/06 14:08:02 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_semval	reduce_cmd_prefix_one(t_semval *rhs, t_minishell *ms)
{
	t_cmd_build	cmd;
	t_word		*new_assign;

	new_assign = NULL;
	cmd.cmd_argv = NULL;
	cmd.assign = NULL;
	cmd.redirs = NULL;
	if (rhs[0].symbol == PM_IO_REDIRECT)
		cmd.redirs = rhs[0].redir;
	else if (rhs[0].symbol == PM_ASSIGNMENT_WORD)
		{
			new_assign = t_word_new(rhs[0].word, rhs[0].quote_type, ms);
			cmd.assign = t_word_arr_add(NULL, new_assign, ms);
		}
	else
		return (sem_none());
	if (rhs[0].symbol == PM_ASSIGNMENT_WORD && !cmd.assign)
		return (sem_none());
	return (sem_cmd_build(PM_CMD_PREFIX, cmd));
}

static t_semval	reduce_cmd_prefix_two(t_semval *rhs, t_minishell *ms)
{
	t_cmd_build	cmd;
	t_word		*new_assign;

	new_assign = NULL;
	cmd = rhs[0].cmd_build;
	if (rhs[1].symbol == PM_IO_REDIRECT)
		redir_add_back(&cmd.redirs, rhs[1].redir);
	else if (rhs[1].symbol == PM_ASSIGNMENT_WORD)
		{
			new_assign = t_word_new(rhs[1].word, rhs[1].quote_type, ms);
			cmd.assign = t_word_arr_add(cmd.assign, new_assign, ms);
		}
	else
		return (sem_none());
	if (rhs[1].symbol == PM_ASSIGNMENT_WORD && !cmd.assign)
		return (sem_none());
	return (sem_cmd_build(PM_CMD_PREFIX, cmd));
}

t_semval	reduce_cmd_prefix(t_semval *rhs, int pop_count, t_minishell *ms)
{
	if (pop_count == 1)
		return (reduce_cmd_prefix_one(rhs, ms));
	if (pop_count == 2)
		return (reduce_cmd_prefix_two(rhs, ms));
	return (sem_none());
}
