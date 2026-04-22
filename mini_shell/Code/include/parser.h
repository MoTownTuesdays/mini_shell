/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:47:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 15:50:04 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "minishell.h"

typedef enum e_parsing_matrix_cols
{
	PM_STATE	= 0,
	PM_ELEMENT,
	PM_ACTION,
	PM_NXT_STATE,
	PM_NUM_REDUCED,
}	t_pm_cols;

typedef enum e_parinsg_matrix_elements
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
	PM_NOTHING = -2,
	PM_END	= -1,
}	t_pm_elm;

typedef enum e_parsing_matrix_actions
{
	PM_A_ACCEPT	= 0,
	PM_A_REDUCE = 1,
	PM_A_GOTO = 2,
	PM_A_SHIFT = 3,
}	t_pm_act;

typedef enum e_parser_result
{
	SYNTAX_ERROR = -2,
	PARSE_FAIL = -1,
	PARSE_SUCCESS = 0,
	SHIFT_DONE = 1,
	REDUCE_DONE = 2,
	ACCEPT = 3,
	REDUCE_READY = 4
}	t_parser_result;

typedef struct s_parser_stacks
{
	size_t		size;
	size_t		capacity;
	int			*states;
	t_semval	*values;
	t_semval	look_tk;
}	t_stack;

int		ft_input_size(t_token *input);
int		get_row(int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);
int		get_init_row(int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);

void	redir_add_back(t_ast_redir **list, t_ast_redir *new);
t_stack	*init_stack(unsigned int capacity, t_minishell *ms);
int		parsing_step(t_stack *prs_stk, int (*prs_mtrx)[PM_COLS],
			t_pm_elm look_tk_symbl, t_minishell *ms);
int		parser(t_token *input, t_minishell *ms);

#endif
