/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 15:11:21 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/16 12:00:47 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	top_state(t_stack *prs_stk)
{
	if (!prs_stk ||prs_stk->size == 0)
		return(-1);
	return(prs_stk->states[prs_stk->size - 1]);
}

static int	grow_stack(t_stack *prs_st, int old_size)
{
	int			new_cap;
	int			*new_states;
	t_semval	*new_values;


	/*
		i think we gotta free some stuff here
	*/
	new_cap = prs_st->capacity * 2;
	new_states = ft_realloc(prs_st->states, old_size,sizeof(int) * new_cap);
	if (!new_states)
		return (FAIL);
	new_values = ft_realloc(prs_st->values, old_size,sizeof(t_semval) * new_cap);
	if (!new_values)
		return (FAIL);
	prs_st->states = new_states;
	prs_st->values = new_values;
	prs_st->capacity = new_cap;

	return (SUCCESS);
}

int	push_entry(t_stack *prs_st, int new_state, t_semval value)
{
	if (prs_st->size >= prs_st->capacity)
	{
		if (grow_stack(prs_st, prs_st->capacity) == FAIL)
			return(FAIL);
	}
	prs_st->states[prs_st->size] = new_state;
	prs_st->values[prs_st->size] = value;
	prs_st->size++;
	return(SUCCESS);
}

static t_semval	pop_entry(t_stack *prs_st)
{
	t_semval	out;

	ft_bzero(&out, sizeof(out)); // so if the function returns early we have zeros instead of shit values
	if (!prs_st || prs_st->size <= 1)
		return (out);
	prs_st->size--;
	out = prs_st->values[prs_st->size];
	return(out);
}
void	pop_right_hand_side(t_stack *prs_stk, t_semval *rhs, int count)
{
	int	i;

	i = count - 1;
	while (i >= 0)
	{
		rhs[i] = pop_entry(prs_stk);
		i--;
	}
}
