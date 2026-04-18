/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:37:08 by jkis              #+#    #+#             */
/*   Updated: 2026/03/31 12:29:12 by mhamedin         ###   ########.fr       */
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
	{
		if (*lexer->position == '\'')
			lexer->position = handle_single_quoted_word(lexer);
		else if (*lexer->position == '"')
			lexer->position = handle_double_quoted_word(lexer);
		else
			lexer->position++;
	}
	word = gc_strndup(start, (lexer->position - start), lexer->minishell);
	if (lexer->token_quote_type == NONE)
	{
		if (ft_strchr(word, '='))
			lexer->position = handle_assignment(lexer, word);
	}
	add_token(lexer, WORD, word, lexer->token_quote_type);
	lexer->token_quote_type = NONE;
	return (lexer->position);
}

char	*handle_single_quoted_word(t_lexer *lexer)
{
	char	*start;

	if (lexer->quote_state == NO_QUOTE)
		lexer->quote_state = SINGLE_QUOTE;
	start = lexer->position;
	lexer->position++;
	while (*lexer->position && *lexer->position != '\'')
		lexer->position++;
	if (!*lexer->position)
		lexer_error(lexer, "minishell: syntax error: unclosed quote");
	else
		lexer->position++;
	if (lexer->token_quote_type == DOUBLE || lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = SINGLE;
	lexer->quote_state = NO_QUOTE;
	return (lexer->position);
}

char	*handle_double_quoted_word(t_lexer *lexer)
{
	char	*start;

	if (lexer->quote_state == NO_QUOTE)
		lexer->quote_state = DOUBLE_QUOTE;
	start = lexer->position;
	lexer->position++;
	while (*lexer->position && *lexer->position != '"')
		lexer->position++;
	if (!*lexer->position)
		lexer_error(lexer, "minishell: syntax error: unclosed quote");
	else
		lexer->position++;
	if (lexer->token_quote_type == SINGLE || lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = DOUBLE;
	lexer->quote_state = NO_QUOTE;
	return (lexer->position);
}

char	*handle_assignment(t_lexer *lexer, char *word)
{
	if (ft_is_valid_assignment(word))
		add_token(lexer, ASSIGNMENT_WORD, word, NONE);
	else
		add_token(lexer, WORD, word, NONE);
	return (lexer->position);
}

const t_token	*tokeniser(t_lexer *lexer)
{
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
