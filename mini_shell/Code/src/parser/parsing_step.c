/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_step.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:20:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/07 18:03:05 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing_action(int row, t_stack *prs_stk, t_minishell *ms);

int	parsing_step(t_stack *prs_stk, t_pm_elm look_tk_symbl, t_minishell *ms)
{
	int			row;
	int			lhs;
	int			pop_count;
	t_semval	reduced_val;
	t_semval	rhs[4];
	int			pars_acts;

	//printf("ACTION LOOKUP: state=%d element=%d\n",
	//	top_state(prs_stk), look_tk_symbl);
	row = get_action_row(prs_stk->mtrx, look_tk_symbl, top_state(prs_stk));
	//debug_print_stack(prs_stk);
	//debug_print_action(row, prs_stk->mtrx);
	if (row == FAIL)
		return (SYNTAX_ERROR);
	pars_acts = parsing_action(row, prs_stk, ms);
	if (pars_acts == SHIFT_DONE || pars_acts == ACCEPT
		|| pars_acts == SYNTAX_ERROR || pars_acts == FAIL)
		return (pars_acts);
	lhs = prs_stk->mtrx[row][PM_NXT_STATE];
	pop_count = prs_stk->mtrx[row][PM_NUM_REDUCED];
	set_rhs(prs_stk, rhs, pop_count);
	//printf("REDUCE lhs=%d pop=%d\n", lhs, pop_count);
	//printf("rhs[0]: symbol=%d type=%d ast=%p word=%s\n",
	//	rhs[0].symbol,
	//	rhs[0].type,
	//	rhs[0].ast,
	//	(rhs[0].type == SEM_WORD && rhs[0].word) ? rhs[0].word : "NULL");
	//printf("BEFORE reduce_by_symbol lhs=%d pop=%d\n", lhs, pop_count);
	reduced_val = reduce_by_symbol(lhs, rhs, pop_count, ms);
	//printf("AFTER reduce_by_symbol type=%d symbol=%d ast=%p\n",
	//	reduced_val.type, reduced_val.symbol, reduced_val.ast);
	if (reduced_val.type == SEM_NONE)
		return (FAIL);
	//printf("LOOKUP: state=%d element=%d\n", top_state(prs_stk), look_tk_symbl);
	row = get_exact_row(prs_stk->mtrx, lhs, top_state(prs_stk));
	if (row == FAIL || prs_stk->mtrx[row][PM_ACTION] != PM_A_GOTO)
		return (SYNTAX_ERROR);
	if (push_entry(prs_stk, prs_stk->mtrx[row][PM_NXT_STATE],
			reduced_val, ms) == FAIL)
		return (FAIL);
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
