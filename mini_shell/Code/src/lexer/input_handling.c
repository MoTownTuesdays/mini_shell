/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:42:00 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 14:01:06 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* one function to get the line from the input (with readline), 
	and store it so it's accessable to the lexer 
	!ms->input is not an error, but EOF (Ctrl-D), 
	exit clean with status 0
	also need to manually add this to our gc allocs list */

#include "minishell.h"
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
	lexer->ms = ms;
}
