/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:26:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/18 13:28:04 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_H
# define AST_H

typedef struct s_ast			t_ast;
typedef struct s_ast_redir	t_ast_redir;

typedef enum e_ast_type
{
	AST_CMD,
	AST_PIPELINE,
	AST_SUBSHELL,
	AST_AND,
	AST_OR,
}	t_ast_type;

typedef enum e_redir_kind
{
	R_IN,
	R_OUT,
	R_APPEND,
	R_HEREDOC,
}	t_redir_kind;

typedef struct s_ast_redir
{
	t_redir_kind	type;
	int				fd;
	char			*target;
	char			*delimiter;
	char			*heredoc_content;
	t_ast_redir		*next;
}	t_ast_redir;

typedef struct s_ast_cmd
{
	char		**cmd_argv;
	char		**assign;
	t_ast_redir	*redirs;
}	t_cmd;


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



t_ast		*create_ast_node (t_ast_type type);
t_ast		*ast_new_cmd (t_cmd	cmd);
t_ast		*ast_new_pipeline(t_ast *left, t_ast *right);
t_ast		*ast_new_subshell(t_ast *child);
t_ast		*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right);
t_ast_redir	*ast_new_redir(t_redir_kind kind, char *value);

#endif
