/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 17:02:15 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/11 14:06:44 by kisjulia         ###   ########.fr       */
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
}	t_error_type;

void	ms_error(t_error_type type, ...);

#endif
