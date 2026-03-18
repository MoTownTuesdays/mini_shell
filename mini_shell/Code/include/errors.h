/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 17:02:15 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/11 16:46:03 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERRORS_H
# define ERRORS_H


// error msgs
# define PARSER_SYNTAX_ERROR_MSG	\
"%s: parse error near `%s'\n"


void	display_error(char *format, ...);


#endif
