/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:42:00 by jkis              #+#    #+#             */
/*   Updated: 2026/04/28 15:17:27 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* one function to get the line from the input (with readline), 
	and store it so it's accessable to the lexer 
	!ms->input is not an error, but EOF (Ctrl-D), 
	exit clean with status 0
	also need to manually add this to our gc allocs list */

#include "lexer.h"
/*
void	get_input_line(t_minishell *ms)
{
	ms->input = readline("minishell$ ");
	if (!ms->input)
		exit_shell();
}
*/
void	init_lexer(t_lexer *lexer, t_minishell *ms)
{
	lexer->token_quote_type = NONE;
	lexer->input = ms->input;
	lexer->position = ms->input;
	lexer->tokens = NULL;
	lexer->last = NULL;
	lexer->error = 0;
	lexer->error_msg = NULL;
	lexer->minishell = ms;
}
