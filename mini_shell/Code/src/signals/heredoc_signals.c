/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:54:00 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/12 23:21:51 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
/*
int	read_heredoc(char *delim)
{
	char *line;
	
	while (1)
	{
		line = readline("> ");
		if (ft_strcmp(line, delim))
		{
			free(line);
			break ;
		}
		write(pipe_fd[1], line, ft_strlen(line));
		write(pipe_fd[1], "\n", 1);
		free(line);
	}
	close(pipe_fd[1]);
	return(pipe_fd[0]);
}
	*/