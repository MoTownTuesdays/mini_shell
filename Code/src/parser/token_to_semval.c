/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_to_semval.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 15:34:30 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 17:00:28 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_semval	sem_operator(int symbol);
static t_semval	sem_operator_from_type(int type);

t_semval	token_to_semval(t_token *input)
{
	if (!input)
		return (sem_none());
	if (input->type == WORD)
		return (sem_word(PM_WORD, input->value, input->quote_type));
	if (input->type == ASSIGNMENT_WORD)
		return (sem_word(PM_ASSIGNMENT_WORD,
				input->value, input->quote_type));
	return (sem_operator_from_type(input->type));
}

static t_semval	sem_operator_from_type(int type)
{
	if (type == END)
		return (sem_operator(PM_END));
	if (type == IN_REDIR)
		return (sem_operator(PM_RED_IN));
	if (type == OUT_REDIR)
		return (sem_operator(PM_RED_OUT));
	if (type == PIPE)
		return (sem_operator(PM_PIPE));
	if (type == HERE_DOC)
		return (sem_operator(PM_HERE_DOC));
	if (type == APPEND)
		return (sem_operator(PM_APPEND));
	if (type == AND_IF)
		return (sem_operator(PM_AND_IF));
	if (type == OR_IF)
		return (sem_operator(PM_OR_IF));
	if (type == L_PAREN)
		return (sem_operator(PM_L_PAREN));
	if (type == R_PAREN)
		return (sem_operator(PM_R_PAREN));
	return (sem_none());
}

static t_semval	sem_operator(int symbol)
{
	t_semval	out;

	out = sem_none();
	out.symbol = symbol;
	return (out);
}
