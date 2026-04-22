/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_cmd_suffix.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 13:54:03 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 16:23:31 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_semval	reduce_cmd_suffix_one(t_semval *rhs, t_minishell *ms)
{
	t_cmd_build	cmd;
	t_word		*new_arg;

	new_arg = NULL;
	cmd.cmd_argv = NULL;
	cmd.assign = NULL;
	cmd.redirs = NULL;
	if (rhs[0].symbol == PM_WORD)
		{
			new_arg = t_word_new(rhs[0].word, rhs[0].quote_type, ms);
			cmd.cmd_argv = t_word_arr_add(NULL,new_arg, ms);
		}
	else if (rhs[0].symbol == PM_IO_REDIRECT)
		cmd.redirs = rhs[0].redir;
	else
		return (sem_none());
	if (rhs[0].symbol == PM_WORD && !cmd.cmd_argv)
		return (sem_none());
	return (sem_cmd_build(PM_CMD_SUFFIX, cmd));
}

static t_semval	reduce_cmd_suffix_two(t_semval *rhs, t_minishell *ms)
{
	t_cmd_build	cmd;
	t_word		*new_arg;

	new_arg = NULL;
	cmd = rhs[0].cmd_build;
	if (rhs[1].symbol == PM_WORD)
		{
			new_arg = t_word_new(rhs[1].word, rhs[1].quote_type, ms);
			cmd.cmd_argv = t_word_arr_add(cmd.cmd_argv,new_arg, ms);
		}
	else if (rhs[1].symbol == PM_IO_REDIRECT)
		redir_add_back(&cmd.redirs, rhs[1].redir);
	else
		return (sem_none());
	if (rhs[1].symbol == PM_WORD && !cmd.cmd_argv)
		return (sem_none());
	return (sem_cmd_build(PM_CMD_SUFFIX, cmd));
}

t_semval	reduce_cmd_suffix(t_semval *rhs, int pop_count, t_minishell *ms)
{
	if (pop_count == 1)
		return (reduce_cmd_suffix_one(rhs, ms));
	if (pop_count == 2)
		return (reduce_cmd_suffix_two(rhs, ms));
	return (sem_none());
}
