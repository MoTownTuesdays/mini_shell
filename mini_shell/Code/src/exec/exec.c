/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:15:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/31 22:02:38 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
	must remmeber that there is a recurisveness / circles within circles thingy happening right here
	basically we will get from the parser a structure like and_or -> pipe_sequence -> command -> simple_command -> etc.
	So for the execution the idea is that exec_binary will have to call exec_pipe_sequnce

	( Actually now thinking about it maybe a recursive approach seems more logicall. ) 31.03.2026, 22:02
*/

int	execution(t_ast *node, t_minishell *m_shell)
{
	int	exec_status;


	exec_status = 0;
	if (node->type == AST_CMD)
		exec_status = exec_cmd(node, m_shell);
	else if (node->type == AST_PIPELINE)
		exec_status = exec_pipeline(node, m_shell);
	else if (node->type == AST_SUBSHELL)
		exec_status = exec_subshell(node, m_shell);
	else if (node->type == AST_AND || node->type == AST_OR)
		exec_status = exec_binary(node->type, node, m_shell);
	else
		exec_status = FAIL;
	return(exec_status);
}

int	exec_pipeline(t_ast *node, t_minishell *m_shell)
{

}
int	exec_subshell(t_ast *node, t_minishell *m_shell)
{

}
int	exec_binary(t_ast_type kind, t_ast *node, t_minishell *m_shell)
{

}
