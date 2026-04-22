/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:33:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 15:49:59 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_parser_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
				t_token *current_tk, t_minishell *ms);
static int	parser_loop(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
				t_token *input, t_minishell *ms);

int	parser(t_token *input, t_minishell *ms)
{
	t_stack			*prs_stk;
	int				parser_status;
	const int		prs_mtrx[PM_ROWS][PM_COLS] = PARSING_MATRIX;

	prs_stk = init_stack(ft_input_size(input) * 2 + 8, ms);
	if (!prs_stk)
		return (FAIL);
	parser_status = parser_loop(prs_stk, prs_mtrx, input, ms);
	if (parser_status != ACCEPT)
		return (parser_status);
	if (prs_stk->size < 2 || prs_stk->values[prs_stk->size - 1].type != SEM_AST)
		return (FAIL);
	return (SUCCESS);
}

static int	parser_loop(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
						t_token *input, t_minishell *ms)
{
	t_token	*current_tk;
	int		step_status;

	current_tk = input;
	while (1)
	{
		step_status = get_parser_step(prs_stk, prs_mtrx, current_tk, ms);
		if (step_status == SHIFT_DONE)
		{
			if (current_tk)
				current_tk = current_tk->next;
		}
		else if (step_status == REDUCE_DONE)
			continue ;
		else
			return (step_status);
	}
}

static int	get_parser_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
							t_token *current_tk, t_minishell *ms)
{
	if (current_tk)
	{
		prs_stk->look_tk = token_to_semval(current_tk);
		return (parsing_step(prs_stk, prs_mtrx, prs_stk->look_tk.symbol, ms));
	}
	prs_stk->look_tk = sem_none();
	return (parsing_step(prs_stk, prs_mtrx, PM_END, ms));
}
