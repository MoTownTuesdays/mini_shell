/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:25:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 21:03:23 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "defines.h"

typedef struct s_exec_pipe_data
{
	pid_t	*pid;
	int		(*pipe_fd)[2];
}	t_pipe_data;

int		execution(t_ast *ast, t_minishell *ms);
int		execute_node(t_exec_ast *node, t_minishell *ms);
int		exec_pipeline(t_exec_ast **items, int pipe_count, t_minishell *ms);
int		exec_subshell(t_exec_ast *child, t_exec_redir *redirs, t_minishell *ms);
int		exec_binary(t_exec_ast *left, t_exec_ast *right, t_exec_ast_type kind,
			t_minishell *ms);
int		exec_cmd(t_exec_cmd *cmd, t_minishell *ms);

//utils
void	close_all_pipe_fd(int pipe_count, int pipe_fd[][2]);
int		create_all_pipes(int pipe_count, int pipe_fd[][2]);
int		wait_for_child(pid_t *pids, int pipe_count);
void	child_exit(int status, t_minishell *ms);
int		wait_child(pid_t pid);
char	**handle_assigns(t_minishell *ms, t_exec_cmd *cmd);
char	**handle_inline_assign(t_minishell *ms, t_exec_cmd *cmd);
char	**copy_env_array(t_minishell *ms);
bool	is_builtin(t_exec_cmd *cmd);
int		run_builtin(t_exec_cmd *cmd, t_minishell *ms);
int		exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms);
void	add_assigns_builtin(t_minishell *ms, t_exec_cmd *cmd);
void	remove_assigns_builtin(t_minishell *ms, t_exec_cmd *cmd);
char	**env_to_array(t_minishell *ms);
int		get_node_count(t_minishell *ms);
char	*node_to_str(t_env *node);
int		exec_in_child(t_exec_cmd *node, t_minishell *ms);
int		exec_fork(t_exec_cmd *node, t_minishell *ms);
char	**get_paths(t_minishell *ms);
char	*get_abs_path(char *cmd, char **paths, t_minishell *ms);
int		handle_redirs(t_exec_redir *redir);
int		handle_in_redir(t_exec_redir *redir);
int		handle_out_redir(t_exec_redir *redir);
int		redir_error(char *issue);

#endif
