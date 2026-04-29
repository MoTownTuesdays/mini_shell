/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 19:54:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/29 12:07:11 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	wait_for_child(pid_t *pids, int pipe_count)
{
	int	j;
	int	status;
	int	last_status;

	j = 0;
	last_status = 0;
	while (j < pipe_count)
	{
		waitpid(pids[j], &status, 0);
		if (j == pipe_count - 1)
		{
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				last_status = 128 + WTERMSIG(status);
		}
		j++;
	}
	return (last_status);
}

int	create_all_pipes(int pipe_count, int pipe_fd[][2])
{
	int	i;

	i = 0;
	while (i < pipe_count)
	{
		if (pipe(pipe_fd[i]) == FAIL)
			return (pipe_error_function());
		i++;
	}
	return (SUCCESS);
}
void	close_child_fd(int pipe_count, int pipe_fd[][2])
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
