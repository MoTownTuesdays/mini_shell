/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_subshell.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 20:42:32 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/05 19:08:37 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	exec_subshell(t_exec_ast *child, t_exec_redir *redirs, t_minishell *ms)
{
	pid_t	pid;
	int		pipe_fd[2];

	pid = fork();
	if (pid == FAIL)
		return (redir_error("fork"));
	if (pid == SUCCESS)
	{
		ms->in_child = true;
		if (handle_redirs(redirs) == FAIL) // mo : i thought we have to pass ms to this
			exit (FAIL); // have to be set to appropriate exit code
		ms->last_exit_status = execution(child, ms);
		exit(ms->last_exit_status);
	}
	else
		close(pipe_fd[1]);
	wait_for_child(&pid, 1);
	return (SUCCESS);
}
