/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:25:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/04 12:23:49 by mhamedin         ###   ########.fr       */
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

typedef	struct s_exec_cmd
{
	char			**value;
	char			**assigns;
	t_exec_redir	*redirs;
}	t_exec_cmd;


int	execution(t_ast *node, t_minishell *m_shell);
int	exec_cmd(t_ast *node, t_minishell *m_shell);
int	exec_pipeline(t_ast *node, t_minishell *m_shell);
int	exec_subshell(t_ast *node, t_minishell *m_shell);
int	exec_binary(t_ast_type kind, t_ast *node, t_minishell *m_shell);



#endif
