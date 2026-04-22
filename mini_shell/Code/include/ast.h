/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:26:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 16:07:23 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_H
# define AST_H

# include "minishell.h"

typedef enum e_ast_type
{
	AST_CMD,
	AST_PIPELINE,
	AST_SUBSHELL,
	AST_AND,
	AST_OR,
}	t_ast_type;

// AST redir kinds
typedef enum e_redir_kind
{
	R_IN,
	R_OUT,
	R_APPEND,
	R_HEREDOC,
}	t_redir_kind;

// text struct for commands
typedef struct s_text_word
{
	char		*value;
	t_quote_type quote_type;
}	t_word;

// struct for redirs in ast nodes
typedef struct s_ast_redir
{
	t_redir_kind	type;
	t_word			*target;
	t_word			*delimiter;
	int				fd;
	char			*heredoc_content;
	t_ast_redir		*next;
}	t_ast_redir;

// AST cmd struct
typedef struct s_ast_cmd
{
	t_word	**cmd_argv;
	t_word	**assign;
	t_ast_redir	*redirs;
}	t_cmd;

// Main AST struct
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



t_ast		*create_ast_node (t_ast_type type, t_minishell *ms);
t_ast		*ast_new_cmd (t_cmd	cmd, t_minishell *ms);
t_ast		*ast_new_pipeline(t_ast *left, t_ast *right, t_minishell *ms);
t_ast		*ast_new_subshell(t_ast *child, t_minishell *ms);
t_ast		*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right, t_minishell *ms);
t_ast_redir	*ast_new_redir(t_redir_kind kind, t_word *value, t_minishell *ms);

#endif
