/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_symbol.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 13:46:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/07 16:40:09 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_semval	reduce_by_symbol_1(int lhs_symbol, t_semval *rhs,
					int pop_count, t_minishell *ms);
static t_semval	reduce_by_symbol_2(int lhs_symbol, t_semval *rhs,
					int pop_count, t_minishell *ms);

t_semval	reduce_by_symbol(int lhs_symbol, t_semval *rhs, int pop_count,
					t_minishell *ms)
{
	if (lhs_symbol == PM_AND_OR || lhs_symbol == PM_PIPE_SEQUENCE
		|| lhs_symbol == PM_COMMAND || lhs_symbol == PM_SUBSHELL
		|| lhs_symbol == PM_SIMPLE_COMMAND || lhs_symbol == PM_CMD_NAME
		|| lhs_symbol == PM_CMD_WORD || lhs_symbol == PM_CMD_SUFFIX
		|| lhs_symbol == PM_CMD_PREFIX)
		return (reduce_by_symbol_1(lhs_symbol, rhs, pop_count, ms));
	else if (lhs_symbol == PM_REDIRECT_LIST || lhs_symbol == PM_IO_REDIRECT
		|| lhs_symbol == PM_IO_FILE || lhs_symbol == PM_FILENAME
		|| lhs_symbol == PM_IO_HERE || lhs_symbol == PM_HERE_END)
		return (reduce_by_symbol_2(lhs_symbol, rhs, pop_count, ms));
	else
		return (sem_none());
}

static t_semval	reduce_by_symbol_1(int lhs_symbol, t_semval *rhs, int pop_count,
							t_minishell *ms)
{
	if (lhs_symbol == PM_AND_OR)
		return (reduce_and_or(rhs, pop_count, ms));
	else if (lhs_symbol == PM_PIPE_SEQUENCE)
		return (reduce_pipe_sequence(rhs, pop_count, ms));
	else if (lhs_symbol == PM_COMMAND)
		return (reduce_command(rhs, pop_count));
	else if (lhs_symbol == PM_SUBSHELL)
		return (reduce_subshell(rhs, pop_count, ms));
	else if (lhs_symbol == PM_SIMPLE_COMMAND)
		return (reduce_simple_command(rhs, pop_count, ms));
	else if (lhs_symbol == PM_CMD_NAME)
		return (reduce_cmd_name(rhs));
	else if (lhs_symbol == PM_CMD_WORD)
		return (reduce_cmd_word(rhs));
	else if (lhs_symbol == PM_CMD_SUFFIX)
		return (reduce_cmd_suffix(rhs, pop_count, ms));
	else if (lhs_symbol == PM_CMD_PREFIX)
		return (reduce_cmd_prefix(rhs, pop_count, ms));
	else
		return (sem_none());
}

static t_semval	reduce_by_symbol_2(int lhs_symbol, t_semval *rhs, int pop_count,
						t_minishell *ms)
{
	if (lhs_symbol == PM_REDIRECT_LIST)
		return (reduce_redirect_list(rhs, pop_count));
	else if (lhs_symbol == PM_IO_REDIRECT)
		return (reduce_io_redirect(rhs));
	else if (lhs_symbol == PM_IO_FILE)
		return (reduce_io_file(rhs, ms));
	else if (lhs_symbol == PM_FILENAME)
		return (reduce_filename(rhs));
	else if (lhs_symbol == PM_IO_HERE)
		return (reduce_io_here(rhs, ms));
	else if (lhs_symbol == PM_HERE_END)
		return (reduce_here_end(rhs));
	else
		return (sem_none());
}
