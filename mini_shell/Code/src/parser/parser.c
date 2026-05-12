/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:33:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/11 13:06:07 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_parser_step(t_stack *prs_stk,
				t_token *current_tk, t_minishell *ms);
static int	parser_loop(t_stack *prs_stk, t_token *input, t_minishell *ms);

t_ast	*parser(t_token *input, t_minishell *ms)
{
	t_stack		*prs_stk;
	t_ast		*ast;
	int			parser_status;
	const int	mtrx[PM_ROWS][PM_COLS] = PARSING_MATRIX;

	prs_stk = init_stack(ft_input_size(input) * 100, ms);
	if (!prs_stk)
		return (NULL);
	prs_stk->mtrx = mtrx;
	if (input->type == END)
		return (NULL);
	parser_status = parser_loop(prs_stk, input, ms);
	if (parser_status != ACCEPT)
		return (NULL);
	if (prs_stk->size < 2 || prs_stk->values[prs_stk->size - 2].type != SEM_AST)
		return (NULL);
	ast = prs_stk->values[prs_stk->size - 2].ast;
	return (ast);
}

static int	parser_loop(t_stack *prs_stk, t_token *input, t_minishell *ms)
{
	t_token	*current_tk;
	int		step_status;

	current_tk = input;
	while (1)
	{
		step_status = get_parser_step(prs_stk, current_tk, ms);
		if (step_status == SHIFT_DONE)
		{
			if (current_tk)
				current_tk = current_tk->next;
		}
		else if (step_status == REDUCE_DONE)
			continue ;
		else if (step_status == SYNTAX_ERROR)
		{
			ms_error(PARSER_ERROR, current_tk);
			//return (SYNTAX_ERROR);   //for debug
			return (1);
		}
		else
			return (step_status);
	}
}

static int	get_parser_step(t_stack *prs_stk,
				t_token *current_tk, t_minishell *ms)
{
	int	symbol;

	if (current_tk)
	{
		prs_stk->look_tk = token_to_semval(current_tk);
		symbol = prs_stk->look_tk.symbol;
	}
	else
	{
		prs_stk->look_tk = sem_none();
		symbol = PM_END;
	}
	return (parsing_step(prs_stk, symbol, ms));
}
