/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:07:44 by jkis              #+#    #+#             */
/*   Updated: 2026/06/06 17:17:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_isspace(char c)
{
	if (c == 32 || (c >= 9 && c <= 13))
		return (1);
	return (0);
}
int	is_assignment_word(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[i])
		return (0);
	if (str[i] != '_' && !ft_isalpha(str[i]))
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	if (str[i] != '=')
		return (0);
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

void	init_lexer(t_lexer *lexer, t_minishell *ms)
{
	lexer->token_quote_type = NONE;
	lexer->unquoted_part = 0; // added by MO
	lexer->input = ms->input;
	lexer->position = ms->input;
	lexer->tokens = NULL;
	lexer->last = NULL;
	lexer->ms = ms;
}
