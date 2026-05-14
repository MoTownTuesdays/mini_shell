/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:15:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 14:22:47 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	execution(t_exec_ast *node, t_minishell *ms)
{
	
	if (!node)
	{
		//fprintf(stderr, "[EXEC] node NULL\n");
		return (FAIL);
	}
	//fprintf(stderr, "[EXEC] type=%d in_child=%d\n", node->type, ms->in_child);
	if (node->type == EXEC_CMD)
		return (exec_cmd(node->cmd, ms));
	if (node->type == EXEC_PIPELINE)
		return (exec_pipeline(node->pipeline.items, node->pipeline.count, ms));
	if (node->type == EXEC_SUBSHELL)
		return (exec_subshell(node->subshell.child, node->subshell.redirs, ms));
	if (node->type == EXEC_AND || node->type == EXEC_OR)
		return (exec_binary(node->and_or.left, node->and_or.right,
				node->type, ms));
	//return (FAIL);  
	//debug try below
	//return (ms->last_exit_status);
	return (1); //not sure about this..
}
