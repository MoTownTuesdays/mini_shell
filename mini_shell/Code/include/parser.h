/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:47:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/05 16:58:25 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "minishell.h"

// Parsing matrix columns
typedef enum e_parsing_matrix_cols
{
	PM_STATE	= 0,
	PM_ELEMENT,
	PM_ACTION,
	PM_NXT_STATE,
	PM_NUM_REDUCED,
}	t_pm_cols;

// Elements of parsing matrix defined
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

// Actions of parsing matrix
typedef enum e_parsing_matrix_actions
{
	PM_A_ACCEPT	= 0,
	PM_A_REDUCE = 1,
	PM_A_GOTO = 2,
	PM_A_SHIFT = 3,
}	t_pm_act;

// Parsing results enum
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

// Types of semantic value for parsing step
typedef enum e_sem_type
{
	SEM_NONE,
	SEM_AST,
	SEM_WORD,
	SEM_REDIR,
	SEM_CMD_BUILD,
}	t_sem_type;

// Parsing AST node types
typedef enum e_ast_type
{
	AST_CMD,
	AST_PIPELINE,
	AST_SUBSHELL,
	AST_AND,
	AST_OR,
}	t_ast_type;

// Parsing AST redir kinds
typedef enum e_redir_kind
{
	R_IN,
	R_OUT,
	R_APPEND,
	R_HEREDOC,
}	t_redir_kind;

// Parser stack for parsing parsing
typedef struct s_parser_stacks
{
	size_t		size;
	size_t		capacity;
	int			*states;
	const int	(*mtrx)[PM_COLS];
	t_semval	*values;
	t_semval	look_tk;
}	t_stack;

// Command struct for parsing
typedef struct s_cmd_build
{
	t_word	**cmd_argv;
	t_word	**assign;
	t_ast_redir	*redirs;
}	t_cmd_build;

// Struct for semnatic value holder for parsing
typedef struct s_semval
{
	t_pm_elm		symbol;
	t_quote_type	quote_type;
	t_sem_type		type;
	union
	{
		t_ast		*ast;
		char		*word;
		t_ast_redir	*redir;
		t_cmd_build	cmd_build;
	};
}	t_semval;

// Text struct for preserving quote type during parsing
typedef struct s_text_word
{
	char		*value;
	t_quote_type quote_type;
}	t_word;

// Redirs in parsing ast nodes
typedef struct s_ast_redir
{
	t_redir_kind		type;
	t_word				*target;
	t_word				*delimiter;
	int					fd;
	struct s_ast_redir	*next;
}	t_ast_redir;

// Parser AST cmd struct
typedef struct s_ast_cmd
{
	t_word	**cmd_argv;
	t_word	**assign;
	t_ast_redir	*redirs;
}	t_cmd;

// Main parser AST struct
typedef struct s_ast
{
	t_ast_type	type;
	union
	{
		t_cmd	cmd;
		struct
		{
			t_ast	**items;
			int		count;
		}	pipeline;
		struct
		{
			t_ast		*child;
			t_ast_redir	*redirs;
		}	subshell;
		struct
		{
			t_ast	*left;
			t_ast	*right;
		}	and_or;
	};
}	t_ast;

/*
	parser functions
*/

int		ft_input_size(t_token *input);
int		get_row(int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);
int		get_init_row(int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);
void	redir_add_back(t_ast_redir **list, t_ast_redir *new);
t_stack	*init_stack(unsigned int capacity, t_minishell *ms);
int		parsing_step(t_stack *prs_stk, t_pm_elm look_tk_symbl, t_minishell *ms);
t_ast	*parser(t_token *input, t_minishell *ms);

/*
	AST functions
*/
t_ast		*create_ast_node (t_ast_type type, t_minishell *ms);
t_ast		*ast_new_cmd (t_cmd	cmd, t_minishell *ms);
t_ast		*ast_new_pipeline(t_ast *left, t_ast *right, t_minishell *ms);
t_ast		*ast_new_subshell(t_ast *child, t_minishell *ms);
t_ast		*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right, t_minishell *ms);
t_ast_redir	*ast_new_redir(t_redir_kind kind, t_word *value, t_minishell *ms);

/*
	semantic value constructors
*/
t_semval	sem_none(void);
t_semval	sem_word(t_pm_elm symbol, char *word, t_quote_type quote_type);
t_semval	sem_redir(t_pm_elm symbol, t_ast_redir *redir);
t_semval	sem_cmd_build(t_pm_elm symbol, t_cmd_build cmd_build);
t_semval	sem_ast(t_pm_elm symbol, t_ast *ast);

/*
	token to semantic value
*/
t_semval	token_to_semval(t_token *input);

/*
	reduction dispatcher
*/
t_semval	reduce_by_symbol(int lhs_symbol, t_semval *rhs, int pop_count,
				t_minishell *ms);

/*
	AST reducers
*/

t_semval	reduce_and_or(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_pipe_sequence(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_command(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_subshell(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_simple_command(t_semval *rhs, int pop_count, t_minishell *ms);

/*
	word_like reductions
*/

t_semval	reduce_cmd_name(t_semval *rhs);
t_semval	reduce_cmd_word(t_semval *rhs);
t_semval	reduce_filename(t_semval *rhs);
t_semval	reduce_here_end(t_semval *rhs);

/*
	redirection-related reductions
*/
t_semval	reduce_io_file(t_semval *rhs, t_minishell *ms);
t_semval	reduce_io_here(t_semval *rhs, t_minishell *ms);
t_semval	reduce_io_redirect(t_semval *rhs);
t_semval	reduce_redirect_list(t_semval *rhs, int pop_count);

/*
	command-building reductions
*/
t_semval	reduce_cmd_prefix(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_cmd_suffix(t_semval *rhs, int pop_count, t_minishell *ms);

/*
	utilities
*/
int			push_entry(t_stack *prs_st, int new_state, t_semval look_tk,
				t_minishell *ms);
int			top_state(t_stack *prs_stk);
void		set_rhs(t_stack *prs_stk, t_semval *rhs,
				int pop_count);
int			t_word_arr_len(t_word **arr);
t_word		*t_word_new(char *value, t_quote_type quote_type, t_minishell *ms);
t_word		**t_word_arr_add(t_word **arr, t_word *word, t_minishell *ms);
t_word		**t_word_arr_merge(t_word **dst, t_word **src, t_minishell *ms);

#endif
