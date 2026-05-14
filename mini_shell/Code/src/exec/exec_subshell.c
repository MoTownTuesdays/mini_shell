/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_subshell.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 20:42:32 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/14 20:07:45 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_subshell(t_exec_ast *child, t_exec_redir *redirs, t_minishell *ms)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == FAIL)
		return (redir_error("fork"));
	if (pid == SUCCESS)
	{
		ms->in_child = false;
		if (handle_redirs(redirs) == FAIL)
			child_exit(1, ms);
		status = execute_node(child, ms);
		child_exit(status, ms);
	}
	status = wait_for_child(&pid, 1);
	return (status);
}
