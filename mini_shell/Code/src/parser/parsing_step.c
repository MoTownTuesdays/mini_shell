/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_step.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:20:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/06 14:07:47 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing_action(int row, t_stack *prs_stk, t_minishell *ms);

int	parsing_step(t_stack *prs_stk, t_pm_elm look_tk_symbl, t_minishell *ms)
{
	int			row;
	t_semval	reduced_val;
	t_semval	rhs[4];
	int			pars_acts;

	row = get_row(prs_stk->mtrx, look_tk_symbl, top_state(prs_stk));
	if (row == FAIL)
		return (SYNTAX_ERROR); // must return look_tk_symbol
	pars_acts = parsing_action(row, prs_stk, ms);
	if (pars_acts == SHIFT_DONE || pars_acts == ACCEPT
		|| pars_acts == SYNTAX_ERROR || pars_acts == FAIL)
		return (pars_acts); // must return look_tk_symbol
	set_rhs(prs_stk, rhs, prs_stk->mtrx[row][PM_NUM_REDUCED]);
	reduced_val = reduce_by_symbol(prs_stk->mtrx[row][PM_NXT_STATE],
			rhs, prs_stk->mtrx[row][PM_NUM_REDUCED], ms);
	if (reduced_val.type == SEM_NONE)
		return (FAIL); // i think here also but im not sure must look through it
	row = get_row(prs_stk->mtrx, prs_stk->mtrx[row][PM_NXT_STATE],
			top_state(prs_stk)); // reduced row part
	if (row == FAIL || prs_stk->mtrx[row][PM_ACTION] != PM_A_GOTO)
		return (SYNTAX_ERROR); //must return look_tk_symbol
	if (push_entry(prs_stk, prs_stk->mtrx[row][PM_NXT_STATE],
		reduced_val, ms) == FAIL)
		return (FAIL); // this is a malloc fail which i think i can remove
	return (REDUCE_DONE);
}

static int	parsing_action(int row, t_stack *prs_stk, t_minishell *ms)
{
	if (prs_stk->mtrx[row][PM_ACTION] == PM_A_SHIFT)
	{
		if (push_entry(prs_stk, prs_stk->mtrx[row][PM_NXT_STATE],
			prs_stk->look_tk, ms) == FAIL)
			return (FAIL);
		return (SHIFT_DONE);
	}
	if (prs_stk->mtrx[row][PM_ACTION] == PM_A_ACCEPT)
		return (ACCEPT);
	if (prs_stk->mtrx[row][PM_ACTION] != PM_A_REDUCE)
		return (SYNTAX_ERROR);
	else
		return (REDUCE_READY);
}
