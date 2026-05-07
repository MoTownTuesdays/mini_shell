/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_to_semval.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 15:34:30 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/07 17:40:56 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_semval	sem_operator(int symbol)
{
	t_semval	out;

	out = sem_none();
	out.symbol = symbol;
	return (out);
}

t_semval	token_to_semval(t_token *input)
{
	t_semval	out;

	if (!input)
		return (sem_none());
	if (input->type == END)
	{
		out = sem_none();
		out.symbol = PM_END;
		return (out);
	}
	if (input->type == WORD)
		return (sem_word(PM_WORD, input->value, input->quote_type));
	if (input->type == ASSIGNMENT_WORD)
		return (sem_word(PM_ASSIGNMENT_WORD, input->value, input->quote_type));
	if (input->type == IN_REDIR)
		return (sem_operator(PM_RED_IN));
	if (input->type == OUT_REDIR)
		return (sem_operator(PM_RED_OUT));
	if (input->type == PIPE)
		return (sem_operator(PM_PIPE));
	if (input->type == HERE_DOC)
		return (sem_operator(PM_HERE_DOC));
	if (input->type == APPEND)
		return (sem_operator(PM_APPEND));
	if (input->type == AND_IF)
		return (sem_operator(PM_AND_IF));
	if (input->type == OR_IF)
		return (sem_operator(PM_OR_IF));
	if (input->type == L_PAREN)
		return (sem_operator(PM_L_PAREN));
	if (input->type == R_PAREN)
		return (sem_operator(PM_R_PAREN));
	return (sem_none());
}
