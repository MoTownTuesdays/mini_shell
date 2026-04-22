/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_step.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:20:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/29 20:57:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing_action(int row, t_stack *prs_stk,
							int (*prs_mtrx)[PM_COLS]);

int	parsing_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
				t_pm_elm look_tk_symbl)
{
	int			row;
	t_semval	reduced_val;
	t_semval	rhs[4];
	int			pars_acts;

	row = get_row(prs_mtrx, look_tk_symbl, top_state(prs_stk));
	if (row == FAIL)
		return (SYNTAX_ERROR);
	pars_acts = parsing_action(row, prs_stk, prs_mtrx);
	if (pars_acts == SHIFT_DONE || pars_acts == ACCEPT ||
		pars_acts == SYNTAX_ERROR || pars_acts == FAIL)
		return(pars_acts);
	set_rhs(prs_stk, rhs, prs_mtrx[row][PM_NUM_REDUCED]);
	reduced_val = reduce_by_symbol(prs_mtrx[row][PM_NXT_STATE],
									rhs, prs_mtrx[row][PM_NUM_REDUCED]);
	if (reduced_val.type == SEM_NONE)
		return(FAIL);
	row = get_row(prs_mtrx, prs_mtrx[row][PM_NXT_STATE],
					top_state(prs_stk)); // reduced row part
	if (row == FAIL || prs_mtrx[row][PM_ACTION] != PM_A_GOTO) // see 1.
		return(SYNTAX_ERROR);
	if(push_entry(prs_stk, prs_mtrx[row][PM_NXT_STATE], reduced_val) == FAIL)
		return (FAIL);
	return (REDUCE_DONE);
}

static int	parsing_action(int row, t_stack *prs_stk,
							int (*prs_mtrx)[PM_COLS])
{
	if(prs_mtrx[row][PM_ACTION] == PM_A_SHIFT)
	{
		if (push_entry(prs_stk, prs_mtrx[row][PM_NXT_STATE],
			prs_stk->look_tk) == FAIL)
			return(FAIL);
		return(SHIFT_DONE);
	}
	if(prs_mtrx[row][PM_ACTION] == PM_A_ACCEPT)
		return(ACCEPT);
	if(prs_mtrx[row][PM_ACTION] != PM_A_REDUCE) // see 1.
		return(SYNTAX_ERROR);
	else
		return(REDUCE_READY);
}
/*
	1. i have to check with the parsing matrix if the steps make sense,
	as in checking the if conditions in that chronological manner. check with the parsing_matrix.
*/
