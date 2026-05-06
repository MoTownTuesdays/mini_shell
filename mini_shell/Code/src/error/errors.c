/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 16:36:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/05 16:53:15 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "errors.h"

void	ms_error(t_error_type type, ...)
{
	va_list	args;
	t_token	*token;

	va_start(args, type);
	token = va_arg(args, t_token *);
	if(type == PARSER_ERROR)
	{
		printf(PARSER_SYNTAX_ERROR_MSG, token->value);
		exit(2);
	}
	if (type == LEXER_ERROR)
	{	
		printf(LEXER_SYNTAX_ERROR_MSG);
		exit(2);
	}
	if (type == EXECUTION_ERROR)

	if (type == EXPANSION_ERROR)
	
	va_end(args);
}
