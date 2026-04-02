/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_sem.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 15:11:21 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/29 21:06:55 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	top_state(t_stack *prs_stk)
{
	if (!prs_stk ||prs_stk->size == 0)
		return(FAIL);
	return(prs_stk->states[prs_stk->size - 1]);
}

static int	grow_stack(t_stack *prs_st, int old_size)
{
	int			new_cap;
	int			*new_states;
	t_semval	*new_values;

	/*
		i think we gotta free some stuff here. gotta think about this.
	*/
	new_cap = prs_st->capacity * 2;
	new_states = ft_realloc(prs_st->states, old_size, sizeof(int) * new_cap);
	if (!new_states)
		return (FAIL);
	new_values = ft_realloc(prs_st->values, old_size, sizeof(t_semval) * new_cap);
	if (!new_values)
		return (FAIL);
	prs_st->states = new_states;
	prs_st->values = new_values;
	prs_st->capacity = new_cap;

	return (SUCCESS);
}

int	push_entry(t_stack *prs_st, int new_state, t_semval look_tk)
{
	if (prs_st->size >= prs_st->capacity)
	{
		if (grow_stack(prs_st, prs_st->capacity) == FAIL)
			return(FAIL);
	}
	prs_st->states[prs_st->size] = new_state;
	prs_st->values[prs_st->size] = look_tk;
	prs_st->size++;
	return(SUCCESS);
}

static t_semval	pop_entry(t_stack *prs_st)
{
	t_semval	rhs;

	ft_bzero(&rhs, sizeof(rhs));
	// so if the function returns early we have zeros instead of shit values
	if (!prs_st || prs_st->size <= 1)
		return (rhs);
	prs_st->size--;
	rhs = prs_st->values[prs_st->size];
	return(rhs);
}
void	set_rhs(t_stack *prs_stk, t_semval *rhs, int pop_count)
{
	int	i;

	i = pop_count - 1;
	while (i >= 0)
	{
		rhs[i] = pop_entry(prs_stk); 
		i--;
	}
}
