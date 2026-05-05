/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_tester.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 14:39:32 by jkis              #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2026/05/04 15:02:19 by kisjulia         ###   ########.fr       */
=======
/*   Updated: 2026/04/30 19:39:27 by mhamedin         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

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
	t_minishell	ms;
	t_lexer		lex;

	ft_bzero(&ms, sizeof(t_minishell));
	ms.garbage = malloc(sizeof(t_garbage));
	ms.garbage->allocs = NULL;
	ms.garbage->fds = NULL;
	ms.input = readline("minishell$ ");
	while (ms.input)
	{
		//init_lexer(&lexer, &ms);
		lexer(&lex, &ms);
		//if (lex.error)
			//printf("Error: %s\n", lex.error_msg);
		//else
			//print_token(lex.tokens);
		gc_free(ms);
		ms.garbage->allocs = NULL;
		free(ms.input);
		ms.input = readline("minishell$ ");
	}
	return (0);
}
