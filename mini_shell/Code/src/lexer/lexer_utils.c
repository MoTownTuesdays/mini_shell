/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:07:44 by jkis              #+#    #+#             */
/*   Updated: 2026/05/12 20:39:48 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_isspace(char c)
{
	if (c == 32 || (c >= 9 && c <= 13))
		return (1);
	return (0);
}

int	ft_is_valid_assignment(char *str)
{
	int	i;

	i = 0;
	while (str[i] == '"' || str[i] == '\'')
		i++;
	if (str[i] != '_' && !ft_isalpha(str[i]))
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '"' || str[i] == '\'')
			break ;
		else if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	*add_token(t_lexer *lexer, t_token_type type,
					char *value, t_quote_type quote_type)
{
	t_token	*new;

	new = gc_malloc(sizeof(t_token), lexer->ms);
	if (!new)
		return (NULL);
	new->type = type;
	new->value = value;
	new->quote_type = quote_type;
	new->next = NULL;
	if (!lexer->tokens)
		lexer->tokens = new;
	else
		lexer->last->next = new;
	lexer->last = new;
	return (new);
}

char	*handle_word_parts(t_lexer *lexer)
{
	char	*updated_position;

	if (*lexer->position == '\'')
	{
		updated_position = handle_single_quoted_word(lexer);
		if (!updated_position)
			return (NULL);
		lexer->position = updated_position;
	}
	else if (*lexer->position == '"')
	{
		updated_position = handle_double_quoted_word(lexer);
		if (!updated_position)
			return (NULL);
		lexer->position = updated_position;
	}
	else
	{
		lexer->unquoted_part = 1;
		if (lexer->token_quote_type != NONE)
			lexer->token_quote_type = MIXED;
		lexer->position++;
	}
	return (lexer->position);
}
/* 
	probably change the error message later to be in line with the
	other ones. do we need to return sth here or just keep it void? 
*/
/*
void	lexer_error(t_lexer *lexer, char *error_msg)
{
	lexer->error = 1;
	lexer->error_msg = error_msg;
}
*/