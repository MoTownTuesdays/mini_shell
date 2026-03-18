/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 20:56:23 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/12 14:25:47 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_stack	*init_stack(unsigned capacity)
{
	t_stack	*prs_st;

	prs_st = (t_stack*)malloc(sizeof(t_stack));
	if (!prs_st)
		return (NULL);
	prs_st->capacity = capacity;
	prs_st->size = 0;
	prs_st->states = malloc(prs_st->capacity * sizeof(int));
	prs_st->values = malloc(prs_st->capacity * sizeof(t_semval));
	if (!prs_st->states || !prs_st->values)
	{
		free(prs_st->states);
		free(prs_st->values);
		free(prs_st);
		return (NULL);
	}
	ft_bzero(prs_st->states, sizeof(int) * capacity);
	ft_bzero(prs_st->values, sizeof(t_semval) * capacity);
	prs_st->states[0] = 0;
	prs_st->values[0] = sem_none();
	prs_st->look_tk = sem_none();
	prs_st->size = 1;
	return (prs_st);
}
