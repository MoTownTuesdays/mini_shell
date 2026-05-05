/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:37:08 by jkis              #+#    #+#             */
/*   Updated: 2026/05/04 15:48:56 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

char	*handle_word(t_lexer *lexer)
{
	char	*start;
	char	*word;

	start = lexer->position;
	while (*lexer->position && !ft_isspace(*lexer->position) \
	&& !ft_isoperator(*lexer->position))
		lexer->position = handle_word_parts(lexer);
	word = gc_strndup(start, (lexer->position - start), lexer->ms);
	if (ft_strchr(word, '='))
		handle_assignment(lexer, word);
	else
		add_token(lexer, WORD, word, lexer->token_quote_type);
	lexer->token_quote_type = NONE;
	lexer->unquoted_part = 0;
	return (lexer->position);
}

char	*handle_single_quoted_word(t_lexer *lexer)
{
	char	*start;

	if (lexer->unquoted_part == 1 || lexer->token_quote_type == DOUBLE || 
		lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = SINGLE;
	start = lexer->position;
	lexer->position++;
	while (*lexer->position && *lexer->position != '\'')
		lexer->position++;
	if (!*lexer->position)
		lexer_error(lexer, "minishell: syntax error: unclosed quote"); // change to ms_error(LEXER_ERROR, current token)
	else
		lexer->position++;
	return (lexer->position);
}

char	*handle_double_quoted_word(t_lexer *lexer)
{
	char	*start;

	if (lexer->unquoted_part == 1 || lexer->token_quote_type == SINGLE || 
		lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = DOUBLE;
	start = lexer->position;
	lexer->position++;
	while (*lexer->position && *lexer->position != '"')
		lexer->position++;
	if (!*lexer->position)
		lexer_error(lexer, "minishell: syntax error: unclosed quote"); // change to ms_error(LEXER_ERROR, current token)
	else
		lexer->position++;
	return (lexer->position);
}

char	*handle_assignment(t_lexer *lexer, char *word)
{
	if (ft_is_valid_assignment(word))
		add_token(lexer, ASSIGNMENT_WORD, word, lexer->token_quote_type);
	else 
		add_token(lexer, WORD, word, NONE);
	return (lexer->position);
}

const t_token	*lexer(t_lexer *lexer, t_minishell *ms)
{
	init_lexer(lexer, ms);
	while (*lexer->position)
	{
		if (ft_isspace(*lexer->position))
			lexer->position++;
		else if (ft_isoperator(*lexer->position))
			handle_operator(lexer);
		else
			handle_word(lexer);
	}
	add_token(lexer, END, NULL, NONE);
	return (lexer->tokens);
}
