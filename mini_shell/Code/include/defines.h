/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 18:47:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 22:22:10 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H

# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/resource.h>
# include <unistd.h>
# include <fcntl.h>
# include <dirent.h>
# include <string.h>
# include <stdlib.h>
# include <termios.h>
# include <term.h>
# include <errno.h>
# include <stdarg.h> // not sure we need this anymore
# include <stdbool.h>
# include <limits.h>
# include <dirent.h>
# include "libft.h"


# ifndef PARSING_MATRIX
#  define PARSING_MATRIX		0
#  define PARSING_DEF			false
# else
#  define PARSING_DEF			true
# endif

# define PM_COLS				5
# define PM_ROWS				192

# define SUCCESS				0
# define FAIL					-1

// error returns
# define MALLOC_FAIL			12

# define NUL_CHAR				'\0'
# define SPACE					' '
# define NEWLINE				'\n'
# define BACKSLASH				'_'
# define SINGLE_QUOTE			'\''
# define DOUBLE_QUOTE			'\"'
# define DOLLAR_SIGN			'$'
# define EQUAL_SIGN				'='
# define QUESTION_MARK			'?'
# define EMPTY_STR				""

# define GLOB					'*'
# define GLOB_MASK				1
# define DOT					'.'

# define PARSER_SYNTAX_ERROR_MSG	"minishell: parse error near `%s'\n"
# define LEXER_SYNTAX_ERROR_MSG		"minishell: syntax error: unclosed quote\n"
# define EXECUTION_ERROR_MSG		"minishel: %s : command not found\n"
# define EXPANSION_ERROR_MSG		"minishell: %s : ambiguous redirect\n"
# define INVALID_IDENTIFIER_MSG		"minishell: %s : not a valid identifier\n"

typedef struct s_minishell	t_minishell;
typedef struct s_semval		t_semval;
typedef struct s_ast_redir	t_ast_redir;
typedef struct s_ast		t_ast;


typedef struct s_minishell t_minishell;
typedef struct s_semval t_semval;
//typedef struct s_word t_word;

// Tokens for the lexer
typedef enum e_token_type
{
	WORD,
	ASSIGNMENT_WORD,
	IN_REDIR,
	OUT_REDIR,
	PIPE,
	HERE_DOC,
	APPEND,
	AND_IF,
	OR_IF,
	L_PAREN,
	R_PAREN,
	END = -1,
}	t_token_type;

// Quote types for the lexer
typedef enum e_quote_type
{
	NONE,
	SINGLE,
	DOUBLE,
	MIXED,
}	t_quote_type;

// Lexing token struct
typedef struct s_token
{
	t_token_type	type;
	t_quote_type	quote_type;
	char			*value;
	struct s_token	*next;
}	t_token;

// Operators defined for lexing
typedef struct s_operator
{
	char			*str;
	t_token_type	type;
}	t_operator;

// Main lexer struct
typedef struct s_lexer
{
	t_quote_type	token_quote_type;
	char			*input;
	char			*position;
	int				unquoted_part;
	t_token			*tokens;
	t_token			*last;
	t_minishell		*ms;
}	t_lexer;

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
	AST_NONE = -1,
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

// Text struct for preserving quote type during parsing
typedef struct s_text_word
{
	char		*value;
	t_quote_type quote_type;
}	t_word;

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

// Execution AST node types
typedef enum e_exec_ast_type
{
	EXEC_CMD,
	EXEC_PIPELINE,
	EXEC_SUBSHELL,
	EXEC_AND,
	EXEC_OR,
}	t_exec_ast_type;

// Redirs in execution ast nodes
typedef struct s_exec_redir
{
	t_redir_kind		type;
	int					fd;
	char				*target;
	char				*delimiter;
	bool				is_delim_quoted;
	int					heredoc_fd;
	struct s_exec_redir	*next;
}	t_exec_redir;

// Command struct for execution
typedef struct s_exec_cmd
{
	char			**value;
	char			**assigns;
	t_exec_redir	*redirs;
}	t_exec_cmd;

// Main execution ast struct
typedef struct s_exec_ast
{
	t_exec_ast_type	type;
	union
	{
		t_exec_cmd	*cmd;
		struct
		{
			struct s_exec_ast	**items;
			int						count;
		}	pipeline;
		struct
		{
			struct s_exec_ast	*child;
			t_exec_redir		*redirs;
		}	subshell;
		struct
		{
			struct s_exec_ast	*left;
			struct s_exec_ast	*right;
		}	and_or;
	};
}	t_exec_ast;

// assigmnet variable holder struct
typedef struct s_var
{
	char			*name;
	char			*value;
	bool			is_exported;
	struct s_var	*next;
}	t_var;

// enviroment for minishell
typedef struct s_env
{
	char			*key;
	char			*value;
	int				is_set;
	struct s_env	*next;
}	t_env;

// main minishell struct
typedef struct s_minishell
{
	t_list		*garbage;
	char		*input;
	t_env		*env_list;
	t_env		*last;
	char		**env_array;
	int			last_exit_status;
	int			running_flag;
	t_var		*var_assigns;
	t_var		*last_var;
	bool		in_child;
	//int		stdin_backup;
	//int		stdout_backup;
	//t_token	*tokens;
}	t_minishell;

#endif
