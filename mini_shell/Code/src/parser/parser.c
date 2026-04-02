/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:33:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/29 16:01:56 by mhamedin         ###   ########.fr       */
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
static int	get_parser_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
							t_token *current_tk);
static int	parser_loop(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
						t_token *input);

int	parser(t_token *input)
{
	t_stack	*prs_stk;
	int		(*prs_mtrx)[PM_COLS];
	int		parser_status;

	prs_mtrx = init_prs_mtrx();
	prs_stk = init_stack(ft_input_size(input) * 2 + 8);
	if (!prs_stk)
		return (FAIL);
	parser_status = parser_loop(prs_stk, prs_mtrx, input);
	if (parser_status != ACCEPT)
		return (parser_status);
	if (prs_stk->size < 2 || prs_stk->values[prs_stk->size - 1].type != SEM_AST)
		return (FAIL);
	return (SUCCESS);
}

static int	parser_loop(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
						t_token *input)
{
	t_token	*current_tk;
	int		step_status;

	current_tk = input;
	while (1)
	{
		step_status = get_parser_step(prs_stk, prs_mtrx, current_tk);
		if (step_status == SHIFT_DONE)
		{
			if (current_tk)
				current_tk = current_tk->next;
		}
		else if (step_status == REDUCE_DONE)
			continue;
		else
			return (step_status);
	}
}

static int	get_parser_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
							t_token *current_tk)
{
	if (current_tk)
	{
		prs_stk->look_tk = token_to_semval(current_tk);
		return (parsing_step(prs_stk, prs_mtrx, prs_stk->look_tk.symbol));
	}
	prs_stk->look_tk = sem_none();
	return (parsing_step(prs_stk, prs_mtrx, PM_END));
}

