/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:42:00 by jkis              #+#    #+#             */
/*   Updated: 2026/01/12 16:42:18 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* one function to get the line from the input (with readline), 
	and store it so it's accessable to the lexer 
	!minishell->input is not an error, but EOF (Ctrl-D), 
	exit clean with status 0
	also need to manually add this to our gc allocs list */

#include "lexer.h"
/*
void	get_input_line(t_minishell *minishell)
{
	minishell->input = readline("minishell$ ");
	if (!minishell->input)
		exit_shell();
}
*/
void	init_lexer(t_lexer *lexer, t_minishell *minishell)
{
	lexer->token_quote_type = NONE;
	lexer->input = minishell->input;
	lexer->position = minishell->input;
	lexer->tokens = NULL;
	lexer->last = NULL;
	lexer->error = 0;
	lexer->error_msg = NULL;
	lexer->minishell = minishell;
}
