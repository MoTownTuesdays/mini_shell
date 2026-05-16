/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:54:00 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/16 16:01:28 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	read_heredoc(t_exec_redir *redir, t_minishell *ms) // probably needs to take t_exec_ast tho, since only that's assigned in main
{
	char	*line;
	int		pipe_fd[2];
	char	*delim_no_quote;


	delim_no_quote = remove_quotes_both(redir->delimiter, ms);
	if (pipe(pipe_fd) == FAIL)
		return (1);
	while (1)
	{
		line = readline("> ");
		if (ft_strcmp(line, delim_no_quote) == 0)
		{
			free(line);
			break ;
		}
		add_history(line);
		if (redir->is_delim_quoted == false)
			expand_parameter(line, ms);
		write(pipe_fd[1], line, ft_strlen(line));
		write(pipe_fd[1], "\n", 1);
		free(line);
	}
	close(pipe_fd[1]);
	return(pipe_fd[0]);
}

void	heredoc_sigint(int sig)
{
	(void)sig;
	g_signal = SIGINT;
	write(1, "\n", 1);
	close(STDIN_FILENO);
}

void	heredoc_signal(void)
{
	signal(SIGINT, heredoc_sigint);
	signal(SIGQUIT, SIG_IGN);
}