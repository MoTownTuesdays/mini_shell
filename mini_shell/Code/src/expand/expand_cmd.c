/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 12:48:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 14:21:49 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exec_cmd	*expand_cmd(t_cmd *ast_cmd, t_minishell *ms)
{
	t_exec_cmd	*expanded_cmd;

	if (!ast_cmd)
		return (NULL);
	expanded_cmd = gc_malloc(sizeof(t_exec_cmd), ms);
	expanded_cmd->value = NULL;
	expanded_cmd->assigns = NULL;
	expanded_cmd->redirs = NULL;
	expanded_cmd->value = expand_word_arr(ast_cmd->cmd_argv, ms);
	if (ast_cmd->cmd_argv && !expanded_cmd->value)
		return (NULL);
	expanded_cmd->assigns = expand_word_arr(ast_cmd->assign, ms);
	if (ast_cmd->assign && !expanded_cmd->assigns)
		return (NULL);
	expanded_cmd->redirs = expand_redirs(ast_cmd->redirs, ms);
	if (ast_cmd->redirs && !expanded_cmd->redirs)
		return (NULL);
	return (expanded_cmd);
}
/*
void	debug_arr(char *name, char **arr)
{
	int	i;

	//fprintf(stderr, "[EXP] %s: ", name);
	if (!arr)
	{
		fprintf(stderr, "(null)\n");
		return ;
	}
	i = 0;
	while (arr[i])
		fprintf(stderr, "[%s] ", arr[i++]);
	fprintf(stderr, "\n");
}
*/