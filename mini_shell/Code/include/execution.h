/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:25:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 16:41:08 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "minishell.h"

typedef struct s_exec_redir
{
	t_redir_kind	type;
	int				fd;
	char			*target;
	char			*delimiter;
	bool			is_delim_quoted;
	int				heredoc_fd;
	t_exec_redir	*next;
}	t_exec_redir;

typedef struct s_exec_cmd
{
	char			**value;
	char			**assigns;
	t_exec_redir	*redirs;
}	t_exec_cmd;

typedef enum e_exec_ast_type
{
	EXEC_CMD,
	EXEC_PIPELINE,
	EXEC_SUBSHELL,
	EXEC_AND,
	EXEC_OR,
}	t_exec_ast_type;

typedef struct s_exec_ast
{
	t_exec_ast_type	type;
	union
	{
		t_exec_cmd	*cmd;
		struct
		{
			struct s_exec_ast	**items;
			int					count;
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


int	execution(t_ast *node, t_minishell *m_shell);
int	exec_cmd(t_ast *node, t_minishell *m_shell);
int	exec_pipeline(t_ast *node, t_minishell *m_shell);
int	exec_subshell(t_ast *node, t_minishell *m_shell);
int	exec_binary(t_ast_type kind, t_ast *node, t_minishell *m_shell);


int		execution(t_ast *node, t_minishell *m_shell);
int		exec_cmd(t_ast *node, t_minishell *m_shell);
int		exec_pipeline(t_ast *node, t_minishell *m_shell);
int		exec_subshell(t_ast *node, t_minishell *m_shell);
int		exec_binary(t_ast_type kind, t_ast *node, t_minishell *m_shell);
int		handle_assigns(t_minishell *ms, t_exec_cmd *cmd);
char	**handle_inline_assign(t_minishell *ms, t_exec_cmd *cmd);
char	**copy_env_array(t_minishell *ms);
int		get_str_count(char **arr);
bool	is_builtin(t_exec_cmd *cmd);
int		run_builtin(t_exec_cmd *cmd, t_minishell *ms);
int		exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms);
char	**env_to_array(t_minishell *ms);
int		get_node_count(t_minishell *minishell);
char	*node_to_str(t_env *node);
int		exec_cmd(t_exec_ast *node, t_minishell *ms);
int		exec_in_child(t_exec_cmd *node, t_minishell *ms);
int		exec_fork(t_exec_cmd *node, t_minishell *ms);
char	**get_paths(t_minishell *ms);
char	*get_abs_path(char *cmd, char **paths);
int		handle_redirs(t_exec_cmd *cmd);
int		handle_in_redir(t_exec_cmd *cmd);
int		handle_out_redir(t_exec_cmd *cmd);
int		redir_error(char *issue);

#endif
