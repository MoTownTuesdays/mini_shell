/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 16:36:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/02/05 17:54:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
	we have to use "errno" and "strerror" and "perror".
	GNU bash has its own errors too when it comes to parsing or lexing.
	I believe the best way to handle errors is to have a
*/


void	display_error(char *format, ...)
{
	va_list	args;

	va_start(args, format);


	va_end(args);

}
