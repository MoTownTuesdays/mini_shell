/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_tester.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 14:39:32 by jkis              #+#    #+#             */
/*   Updated: 2026/03/24 15:46:12 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <stdio.h>

const char	*token_type_to_str(t_token_type type)
{
	if (type == WORD)
		return ("WORD");
	else if (type == ASSIGNMENT_WORD)
		return ("ASSIGNMENT_WORD");
	else if (type == IN_REDIR)
		return ("IN_REDIR");
	else if (type == OUT_REDIR)
		return ("OUT_REDIR");
	else if (type == PIPE)
		return ("PIPE");
	else if (type == HERE_DOC)
		return ("HERE_DOC");
	else if (type == APPEND)
		return ("APPEND");
	else if (type == AND_IF)
		return ("AND_IF");
	else if (type == OR_IF)
		return ("OR_IF");
	else if (type == L_PAREN)
		return ("L_PAREN");
	else if (type == R_PAREN)
		return ("R_PAREN");
	else if (type == END)
		return ("END");
	else
		return ("UNKNOWN");
}

const char	*quote_type_to_str(t_quote_type quote_type)
{
	if (quote_type == NONE)
		return ("NONE");
	else if (quote_type == SINGLE)
		return ("SINGLE");
	else if (quote_type == DOUBLE)
		return ("DOUBLE");
	else if (quote_type == MIXED)
		return ("MIXED");
	else
		return ("UNKNOWN");
}

static void	print_token(t_token *token)
{
	while (token)
	{
		printf("[%-12s]", token_type_to_str(token->type));
		printf("%s ", token->value);
		printf("(%s)", quote_type_to_str(token->quote_type));
		printf("\n");
		token = token->next;
	}
}

int	main(void)
{
	t_minishell	minishell;
	t_lexer		lexer;

	ft_bzero(&minishell, sizeof(t_minishell));
	minishell.garbage = malloc(sizeof(t_garbage));
	minishell.garbage->allocs = NULL;
	minishell.garbage->fds = NULL;
	minishell.input = readline("minishell$ ");
	while (minishell.input)
	{
		init_lexer(&lexer, &minishell);
		tokeniser(&lexer);
		if (lexer.error)
			printf("Error: %s\n", lexer.error_msg);
		else
			print_token(lexer.tokens);
		gc_free(&minishell);
		minishell.garbage->allocs = NULL;
		free(minishell.input);
		minishell.input = readline("minishell$ ");
	}
	return (0);
}
