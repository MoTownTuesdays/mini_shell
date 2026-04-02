/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 17:02:15 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/01 13:29:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERRORS_H
# define ERRORS_H

# include "minishell.h"
// error msgs
# define PARSER_SYNTAX_ERROR_MSG	\
"%s: parse error near `%s'\n"


void	display_error(char *format, ...);


#endif
