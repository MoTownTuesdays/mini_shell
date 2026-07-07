/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 16:36:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/06/08 13:20:28 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	put_error_format(char *format, char *str);

void	ms_error(t_error_type type, ...)
{
	va_list	args;
	char	*token;

	token = NULL;
	va_start(args, type);
	if (type != LEXER_ERROR)
		token = va_arg(args, char *);
	if (type == PARSER_ERROR)
		put_error_format(PARSER_SYNTAX_ERROR_MSG, token);
	else if (type == LEXER_ERROR)
		ft_putstr_fd(LEXER_SYNTAX_ERROR_MSG, STDERR_FILENO);
	else if (type == EXECUTION_ERROR)
		put_error_format(EXECUTION_ERROR_MSG, token);
	else if (type == EXPANSION_ERROR)
		put_error_format(EXPANSION_ERROR_MSG, token);
	else if (type == INVALID_IDENTIFIER)
		put_error_format(INVALID_IDENTIFIER_MSG, token);
	else if (type == INVALID_OPERAOTR)
		ft_putstr_fd(INVALID_OPERATOR_MSG, STDERR_FILENO);
	else if (type == PERMISSION_ERROR)
		perror(token);
	va_end(args);
}

static void	put_error_format(char *format, char *str)
{
	int		i;
	char	c[2];

	i = 0;
	c[1] = '\0';
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1] == 's')
		{
			if (str)
				ft_putstr_fd(str, STDERR_FILENO);
			i += 2;
		}
		else
		{
			c[0] = format[i];
			ft_putstr_fd(c, STDERR_FILENO);
			i++;
		}
	}
}
