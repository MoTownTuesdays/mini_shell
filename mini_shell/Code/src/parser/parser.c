/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:33:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 12:59:17 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int		get_parser_step(t_stack *prs_stk,
					t_token *current_tk, t_minishell *ms);
static int		parser_loop(t_stack *prs_stk, t_token *input, t_minishell *ms);
static t_ast	*return_final_ast(t_stack *stk);


t_ast	*parser(t_token *input, t_minishell *ms)
{
	t_stack		*prs_stk;
	int			parser_status;
	const int	mtrx[PM_ROWS][PM_COLS] = PARSING_MATRIX;

	prs_stk = init_stack(ft_input_size(input) * 100, ms);
	if (!prs_stk)
		return (NULL);
	prs_stk->mtrx = mtrx;
	if (input->type == END)
		return (NULL);
	parser_status = parser_loop(prs_stk, input, ms);
	//fprintf(stderr, "[PARSER STATUS] %d\n", parser_status);
	//debug_print_stack(prs_stk);
	if (parser_status != ACCEPT)
		return (NULL);
	return (return_final_ast(prs_stk));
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

static t_ast	*return_final_ast(t_stack *stk)
{
	int	i;

	i = stk->size - 1;
	while (i >= 0)
	{
		if (stk->values[i].type == SEM_AST && stk->values[i].ast)
			return (stk->values[i].ast);
		i--;
	}
	return (NULL);
}