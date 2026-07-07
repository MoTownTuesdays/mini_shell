/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 21:58:41 by jkis              #+#    #+#             */
/*   Updated: 2026/05/17 16:49:45 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H

# include "defines.h"

void	heredoc_error(char *delim);
int		write_heredoc_line(t_exec_redir *redir, int fd,
			char *line, t_minishell *ms);
int		handle_heredoc_pipeline(t_exec_ast *node, t_minishell *ms);
int		read_heredoc(t_exec_redir *redir, int pipe_fd[2], t_minishell *ms);
int		handle_heredoc_redirs(t_exec_redir *redir, t_minishell *ms);
int		handle_heredocs(t_exec_ast *node, t_minishell *ms);
void	heredoc_sigint(int sig);
void	heredoc_signal(void);
void	close_heredoc_fds(t_exec_ast *node);

#endif