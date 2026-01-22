/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:47:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/01/20 18:15:01 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# ifndef PARSING_MATRIX
#  define PARSING_MATRIX	0
#  define PARSING_DEF	false
# else
#  define PARSING_DEF	true
# endif

typedef enum e_pm_cols
{
	PM_STATE	= 0,
	PM_ELM,
	PM_ACTION,
	PM_NXT_STATE,
	PM_NUM_REDUCED,
}	t_pm_cols;

typedef enum e_pm_elements
{
	PM_WORD	= 0,
	PM_ASSIGNMENT_WORD = 1,
	PM_RED_IN = 2,
	PM_RED_OUT = 3,
	PM_PIPE = 4,
	PM_HERE_DOC = 5,
	PM_APPEND = 6,
	PM_AND_IF = 7,
	PM_OR_IF = 8,
	PM_L_PAREN = 9,
	PM_R_PAREN = 10,
	PM_AND_OR	= 100,
	PM_PIPE_SEQUENCE = 101,
	PM_COMMAND = 102,
	PM_SUBSHELL = 103,
	PM_SIMPLE_COMMAND = 104,
	PM_CMD_NAME = 105,
	PM_CMD_WORD = 106,
	PM_CMD_PREFIX = 107,
	PM_CMD_SUFFIX = 108,
	PM_REDIRECT_LIST = 109,
	PM_IO_REDIRECT	= 110,
	PM_IO_FILE = 111,
	PM_FILENAME = 112,
	PM_IO_HERE = 113,
	PM_HERE_END = 114,
	PM_END	= -1,
	PM_NOTHING = -2,
}	t_pm_elements;

typedef enum e_pm_actions
{
	PM_A_ACCEPT	= 0,
	PM_A_REDUCE = 1,
	PM_A_GOTO = 2,
	PM_A_SHIFT = 3,
}	t_pm_actions;


#endif
