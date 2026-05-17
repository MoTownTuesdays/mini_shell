/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_debug.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 17:25:50 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:26:12 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char	*sem_type_name(t_sem_type type)
{
	if (type == SEM_NONE)
		return ("SEM_NONE");
	if (type == SEM_AST)
		return ("SEM_AST");
	if (type == SEM_WORD)
		return ("SEM_WORD");
	if (type == SEM_REDIR)
		return ("SEM_REDIR");
	if (type == SEM_CMD_BUILD)
		return ("SEM_CMD_BUILD");
	return ("UNKNOWN");
}

static const char	*action_name(int action)
{
	if (action == PM_A_ACCEPT)
		return ("ACCEPT");
	if (action == PM_A_REDUCE)
		return ("REDUCE");
	if (action == PM_A_GOTO)
		return ("GOTO");
	if (action == PM_A_SHIFT)
		return ("SHIFT");
	return ("UNKNOWN");
}

void	debug_print_stack(t_stack *stk)
{
	size_t	i;

	if (!stk)
		return ;
	printf("\n--- PARSER STACK ---\n");
	printf("size: %zu\n", stk->size);
	i = 0;
	while (i < stk->size)
	{
		printf("[%zu] state=%d symbol=%d sem=%s",
			i,
			stk->states[i],
			stk->values[i].symbol,
			sem_type_name(stk->values[i].type));
		if (stk->values[i].type == SEM_WORD && stk->values[i].word)
			printf(" word=\"%s\"", stk->values[i].word);
		printf("\n");
		i++;
	}
	printf("lookahead: symbol=%d sem=%s",
		stk->look_tk.symbol,
		sem_type_name(stk->look_tk.type));
	if (stk->look_tk.type == SEM_WORD && stk->look_tk.word)
		printf(" word=\"%s\"", stk->look_tk.word);
	printf("\n--------------------\n");
}

void	debug_print_action(int row, const int (*mtrx)[PM_COLS])
{
	if (row == -1)
	{
		printf("ACTION ROW: not found\n");
		return ;
	}
	printf("ACTION ROW: row=%d state=%d element=%d action=%s next=%d pop=%d\n",
		row,
		mtrx[row][PM_STATE],
		mtrx[row][PM_ELEMENT],
		action_name(mtrx[row][PM_ACTION]),
		mtrx[row][PM_NXT_STATE],
		mtrx[row][PM_NUM_REDUCED]);
}
