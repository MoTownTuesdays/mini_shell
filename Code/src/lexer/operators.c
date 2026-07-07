/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operators.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 18:08:01 by jkis              #+#    #+#             */
/*   Updated: 2026/06/08 13:19:42 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_isoperator(char c)
{
	if (c == '|' || c == '<' || c == '>'
		|| c == '(' || c == ')' || c == '&')
		return (1);
	return (0);
}

t_operator	*get_operator_table(void)
{
	static t_operator	operators[] = {
	{"||", OR_IF},
	{"|", PIPE},
	{"<<", HERE_DOC},
	{"<", IN_REDIR},
	{">>", APPEND},
	{">", OUT_REDIR},
	{"&&", AND_IF},
	{"(", L_PAREN},
	{")", R_PAREN},
	{NULL, END}
	};

	return (operators);
}

t_operator	which_operator(t_lexer *lexer)
{
	size_t		len;
	int			i;
	t_operator	*operators;
	t_operator	current_op;

	operators = get_operator_table();
	i = 0;
	while (operators[i].str)
	{
		len = ft_strlen(operators[i].str);
		if (ft_strncmp(lexer->position, operators[i].str, len) == 0)
		{
			current_op.type = operators[i].type;
			current_op.str = operators[i].str;
			return (current_op);
		}
		i++;
	}
	current_op.type = END;
	current_op.str = NULL;
	return (current_op);
}

char	*handle_operator(t_lexer *lexer)
{
	t_operator	current_op;

	current_op = which_operator(lexer);
	if (!current_op.str)
	{
		ms_error(INVALID_OPERAOTR, INVALID_OPERATOR_MSG);
		return (NULL);
	}
	add_token(lexer, current_op.type,
		gc_strdup(current_op.str, lexer->ms), NONE);
	lexer->position += ft_strlen(current_op.str);
	return (lexer->position);
}

int	is_command_start_token(t_token_type type)
{
	return (type == L_PAREN
		|| type == PIPE
		|| type == AND_IF
		|| type == OR_IF);
}
