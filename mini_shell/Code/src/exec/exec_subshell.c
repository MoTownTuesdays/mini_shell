/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_subshell.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 20:42:32 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/14 17:05:19 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_subshell(t_exec_ast *child, t_exec_redir *redirs, t_minishell *ms)
{
	pid_t	pid;
	int		status;

	//fprintf(stderr, "[SUB] before fork child=%p\n", child);
	pid = fork();
	if (pid == FAIL)
		return (redir_error("fork"));
	if (pid == SUCCESS)
	{
		ms->in_child = false;
		if (handle_redirs(redirs) == FAIL)
			exit (1);
		status = execution(child, ms);
		//fprintf(stderr, "[SUB CHILD] after execution status=%d\n", status);
		ms_cleanup(ms);
		exit(status);
	}
	status = wait_for_child(&pid, 1);
	return (status);
}
