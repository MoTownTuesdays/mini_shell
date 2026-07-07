/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_word.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 15:45:55 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/06 14:08:16 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	reduce_filename(t_semval *rhs)
{
	t_semval	out;

	out.symbol = PM_FILENAME;
	out.type = SEM_WORD;
	out.word = rhs[0].word;
	out.quote_type = rhs[0].quote_type;
	return (out);
}

t_semval	reduce_here_end(t_semval *rhs)
{
	t_semval	out;

	out.symbol = PM_HERE_END;
	out.type = SEM_WORD;
	out.word = rhs[0].word;
	out.quote_type = rhs[0].quote_type;
	return (out);
}

t_semval	reduce_cmd_name(t_semval *rhs)
{
	t_semval	out;

	out.symbol = PM_CMD_NAME;
	out.type = SEM_WORD;
	out.word = rhs[0].word;
	out.quote_type = rhs[0].quote_type;
	return (out);
}

t_semval	reduce_cmd_word(t_semval *rhs)
{
	t_semval	out;

	out.symbol = PM_CMD_WORD;
	out.type = SEM_WORD;
	out.word = rhs[0].word;
	out.quote_type = rhs[0].quote_type;
	return (out);
}
