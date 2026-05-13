/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 17:02:15 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 22:19:11 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERRORS_H
# define ERRORS_H

# include "minishell.h"

// different error types to be passed to ms_error function
typedef enum e_error_section
{
	PARSER_ERROR,
	LEXER_ERROR,
	EXECUTION_ERROR,
	EXPANSION_ERROR,
	PERMISSION_ERROR, //this we might not need	
	INVALID_IDENTIFIER,
}	t_error_type;

void	ms_error(t_error_type type, ...);

#endif
