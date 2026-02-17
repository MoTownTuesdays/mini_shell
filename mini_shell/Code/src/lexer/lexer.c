/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:37:08 by jkis              #+#    #+#             */
/*   Updated: 2026/01/12 14:41:39 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

char	*handle_operator(char *input)
{
	return (lexer->position);
}

char	*handle_word(char *input)
{
	add_token(lexer, WORD, gc_strdup(word));
	return (lexer->position);
}


char	*handle_assignment(char *input)
{
	add_token(lexer, ASSIGNEMNT_WORD, gc_strdup(word))

	else 
		add_token(lexer, WORD, gc_strdup(word))
	return (lexer->position);
}

t_token	*tokeniser(t_lexer *lexer)
{
	while (*lexer->position)
	{
		if (ft_isspace(lexer->position))
			i++;
		if (ft_is_operator(input[i]))
			handle_operator(input);
		else
			handle_word(input);
	}
	return (lexer->tokens);
}
