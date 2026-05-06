/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_to_semval.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 15:34:30 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/06 14:08:19 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	token_to_semval(t_token *input)
{
	if (!input)
		return (sem_none());
	else if (input->type == WORD)
		return (sem_word(PM_WORD, input->value, input->quote_type));
	else if (input->type == ASSIGNMENT_WORD)
		return (sem_word(PM_ASSIGNMENT_WORD, input->value, input->quote_type));
	return (sem_none());
}
