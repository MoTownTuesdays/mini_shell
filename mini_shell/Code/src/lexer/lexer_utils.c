/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 16:07:44 by jkis              #+#    #+#             */
/*   Updated: 2026/03/31 12:26:40 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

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
	if (str[0] != '_' && !ft_isalpha(str[0]))
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	*add_token(t_lexer *lexer, t_token_type type,
					char *value, t_quote_type quote_type)
{
	t_token	*new;

	new = gc_malloc(sizeof(t_token), lexer->minishell);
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

void	init_lexer(t_lexer *lexer, t_minishell *minishell)
{
	lexer->quote_state = NO_QUOTE;
	lexer->token_quote_type = NONE;
	lexer->input = minishell->input;
	lexer->position = minishell->input;
	lexer->tokens = NULL;
	lexer->last = NULL;
	lexer->error = 0;
	lexer->error_msg = NULL;
	lexer->minishell = minishell;
}

/* probably change the error message later to be in line with the
	other ones. do we need to return sth here or just keep it void? */

void	lexer_error(t_lexer *lexer, char *error_msg)
{
	lexer->error = 1;
	lexer->error_msg = error_msg;
}
