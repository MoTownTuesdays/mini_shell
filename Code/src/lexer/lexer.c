/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:37:08 by jkis              #+#    #+#             */
/*   Updated: 2026/06/08 13:13:01 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*handle_word(t_lexer *lexer)
{
	char	*start;
	char	*word;
	char	*updated_position;

	start = lexer->position;
	while (*lexer->position && !ft_isspace(*lexer->position)
		&& !ft_isoperator(*lexer->position))
	{
		updated_position = handle_word_parts(lexer);
		if (!updated_position)
			return (NULL);
		lexer->position = updated_position;
	}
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
	if (lexer->unquoted_part == 1 || lexer->token_quote_type == DOUBLE
		|| lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = SINGLE;
	lexer->position++;
	while (*lexer->position && *lexer->position != '\'')
		lexer->position++;
	if (!*lexer->position)
	{
		ms_error(LEXER_ERROR, LEXER_SYNTAX_ERROR_MSG);
		return (NULL);
	}
	else
		lexer->position++;
	return (lexer->position);
}

char	*handle_double_quoted_word(t_lexer *lexer)
{
	if (lexer->unquoted_part == 1 || lexer->token_quote_type == SINGLE
		|| lexer->token_quote_type == MIXED)
		lexer->token_quote_type = MIXED;
	else
		lexer->token_quote_type = DOUBLE;
	lexer->position++;
	while (*lexer->position && *lexer->position != '"')
		lexer->position++;
	if (!*lexer->position)
	{
		ms_error(LEXER_ERROR, LEXER_SYNTAX_ERROR_MSG);
		return (NULL);
	}
	else
		lexer->position++;
	return (lexer->position);
}

char	*handle_assignment(t_lexer *lexer, char *word)
{
	if (lexer->token_quote_type == NONE && is_assignment_word(word))
	{
		if (!lexer->tokens)
			add_token(lexer, ASSIGNMENT_WORD, word, lexer->token_quote_type);
		else if (lexer->last->type == ASSIGNMENT_WORD
			|| is_command_start_token(lexer->last->type))
			add_token(lexer, ASSIGNMENT_WORD, word, lexer->token_quote_type);
		else
			add_token(lexer, WORD, word, lexer->token_quote_type);
	}
	else
		add_token(lexer, WORD, word, lexer->token_quote_type);
	return (lexer->position);
}

t_token	*lexer(t_lexer *lexer, t_minishell *ms)
{
	init_lexer(lexer, ms);
	while (*lexer->position)
	{
		if (ft_isspace(*lexer->position))
			lexer->position++;
		else if (ft_isoperator(*lexer->position))
		{
			if (!handle_operator(lexer))
				return (NULL);
		}
		else if (!handle_word(lexer))
			return (NULL);
	}
	add_token(lexer, END, NULL, NONE);
	return (lexer->tokens);
}
