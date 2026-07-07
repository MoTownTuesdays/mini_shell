/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 19:54:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 20:44:40 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	wait_status_to_exit_code(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

int	wait_for_child(pid_t *pids, int pipe_count)
{
	int	j;
	int	status;
	int	last_status;

	j = 0;
	last_status = 1;
	while (j < pipe_count)
	{
		if (waitpid(pids[j], &status, 0) == -1)
			last_status = 1;
		else if (j == pipe_count - 1)
			last_status = wait_status_to_exit_code(status);
		j++;
	}
	return (last_status);
}

int	create_all_pipes(int pipe_count, int pipe_fd[][2])
{
	int	i;

	i = 0;
	while (i < pipe_count - 1)
	{
		if (pipe(pipe_fd[i]) == FAIL)
			return (redir_error("pipe"));
		i++;
	}
	return (SUCCESS);
}

void	close_all_pipe_fd(int pipe_count, int pipe_fd[][2])
{
	int	j;

	j = 0;
	while (j < pipe_count - 1)
	{
		close(pipe_fd[j][0]);
		close(pipe_fd[j][1]);
		j++;
	}
}
