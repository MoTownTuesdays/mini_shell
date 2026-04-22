/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_binary.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 22:05:30 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 17:46:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_binary(t_exec_ast *left, t_exec_ast *right, t_exec_ast_type kind,
				t_minishell *ms)
{
	int	cmd_exit_status;

	cmd_exit_status = execution(left, ms);
	if (kind == EXEC_AND)
	{
	    if (cmd_exit_status == SUCCESS)
	        cmd_exit_status = execution(right, ms);
	}
	else if (kind == EXEC_OR)
	{
	    if (cmd_exit_status != SUCCESS)
	        cmd_exit_status = execution(right, ms);
	}
	return (cmd_exit_status);
}
