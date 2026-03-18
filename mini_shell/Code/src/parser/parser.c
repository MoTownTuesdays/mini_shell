/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:33:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/16 16:51:03 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
	i ended up choosing to use the parsing matrix as it is with the -D flag and
	have get_row function and get_state functions. idk if i will come to regret the choice
	but it is what it is!!

	this made the struct "t_prs_mt" redundent and the approach of turning the parsing_matrix
	into a list or a string of arrays will not be needed. the idea is again simplfied
	and i hope it is the last time for that.
*/


int	parsing_step(t_stack *prs_stk, int prs_mtrx[PM_ROWS][PM_COLS],
				int current_element)
{
	int			row;
	int			goto_row;
	t_semval	reduced_val;
	t_semval	rhs[4];

	row = get_row(prs_mtrx, current_element, top_state(prs_stk));
	if (row == -1)
		return (SYNTAX_ERROR);
	if (prs_mtrx[row][PM_ACTION] == PM_A_SHIFT)
	{
		if (push_entry(prs_stk, prs_mtrx[row][PM_NXT_STATE],
			prs_stk->look_tk) == FAIL)
			return(FAIL);
		return(SHIFT_DONE);
	}
	if (prs_mtrx[row][PM_ACTION] == PM_A_ACCEPT)
		return(ACCEPT);
	if (prs_mtrx[row][PM_ACTION] != PM_A_REDUCE) // see 1.
		return(SYNTAX_ERROR);
	pop_right_hand_side(prs_stk, rhs, prs_mtrx[row][PM_NUM_REDUCED]);
	reduced_val = reduce_by_symbol(prs_mtrx[row][PM_NXT_STATE],
					rhs, prs_mtrx[row][PM_NUM_REDUCED]);
	if (reduced_val.type == SEM_NONE)
		return(FAIL);
	goto_row = get_row(prs_mtrx, prs_mtrx[row][PM_NXT_STATE],
								top_state(prs_stk));
	if (goto_row == -1 || prs_mtrx[goto_row][PM_ACTION] != PM_A_GOTO) // see 1.
		return(SYNTAX_ERROR);
	if(push_entry(prs_stk, prs_mtrx[goto_row][PM_NXT_STATE],
											reduced_val) == FAIL)
		return (FAIL);
	return (REDUCE_DONE);
}

/*
	1. i have to check with the parsing matrix if the steps make sense,
	as in checking the if conditions in that chronological manner. check with the parsing_matrix.
*/

int	parser(t_token *input)
{
	t_stack	*prs_stk;
	t_token	*current_tk;
	int		**prs_mtrx;
	int		parser_step;

	prs_mtrx = init_prs_mtrx(prs_mtrx);
	prs_stk = init_stack(ft_input_size(input) * 2);
	if (!prs_stk)
		return(FAIL);
	current_tk = input;
	while(1)
	{
		if (current_tk)
		{
			prs_stk->look_tk = token_to_semval(current_tk);
			parser_step = parsing_step(prs_stk, prs_mtrx, current_tk->type);
		}
		else
		{
			prs_stk->look_tk = sem_none();
			parser_step = parsing_step(prs_stk, prs_mtrx, PM_END);
		}
		if (parser_step == SHIFT_DONE)
		{
			if(current_tk)
				current_tk = current_tk->next;
		}
		else if (parser_step == SYNTAX_ERROR)
			return (SYNTAX_ERROR);
		else if (parser_step == ACCEPT)
			break;
		else // looks sus
			return(parser_step);
	}
	if (prs_stk->size < 2 || prs_stk->values[prs_stk->size].type != SEM_AST)
		return (FAIL);
	return (SUCCESS);
}
