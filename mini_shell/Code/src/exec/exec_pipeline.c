/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 12:15:16 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/14 20:18:05 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_redirect(int loop_idx, int pipe_count, int (*pipe_fd)[2],
				t_minishell *ms);
static int	fork_children(t_pipe_data *pipe_data, t_exec_ast **items,
				int pipe_count, t_minishell *ms);

int	exec_pipeline(t_exec_ast **items, int pipe_count, t_minishell *ms)
{
	t_pipe_data	pipe_data;

	pipe_data.pid = gc_malloc(sizeof(pid_t) * pipe_count, ms);
	pipe_data.pipe_fd = gc_malloc(sizeof(int [2]) * (pipe_count - 1), ms);
	if (create_all_pipes(pipe_count, pipe_data.pipe_fd) == FAIL)
		return (FAIL);
	if (fork_children(&pipe_data, items, pipe_count, ms) == FAIL)
	{
		close_all_pipe_fd(pipe_count, pipe_data.pipe_fd);
		return (FAIL);
	}
	close_all_pipe_fd(pipe_count, pipe_data.pipe_fd);
	return (wait_for_child(pipe_data.pid, pipe_count));
}

static int	fork_children(t_pipe_data *pipe_data, t_exec_ast **items,
			int pipe_count, t_minishell *ms)
{
	int	j;

	j = 0;
	while (j < pipe_count)
	{
		pipe_data->pid[j] = fork();
		if (pipe_data->pid[j] == FAIL)
			return (redir_error("fork"));
		if (pipe_data->pid[j] == SUCCESS)
		{
			ms->in_child = true;
			child_redirect(j, pipe_count, pipe_data->pipe_fd, ms);
			ms->last_exit_status = execute_node(items[j], ms);
			child_exit(ms->last_exit_status, ms);
		}
		j++;
	}
	return (SUCCESS);
}

static void	child_redirect(int loop_idx, int pipe_count, int (*pipe_fd)[2],
				t_minishell *ms)
{
	/* not first cmd: stdin comes from previous pipe read end */
	if (loop_idx > 0)
	{
		if (dup2(pipe_fd[loop_idx - 1][0], STDIN_FILENO) == FAIL)
			child_exit(redir_error("dup2"), ms);
	}
	/* not last cmd: stdout goes to current pipe write end */
	if (loop_idx < pipe_count - 1)
	{
		if (dup2(pipe_fd[loop_idx][1], STDOUT_FILENO) == FAIL)
			child_exit(redir_error("dup2"), ms);
	}
	/* after dup2, child must close all original pipe fds */
	close_all_pipe_fd(pipe_count, pipe_fd);
}
