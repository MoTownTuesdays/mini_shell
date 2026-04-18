/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 12:48:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 17:48:39 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exec_cmd	*expand_cmd(t_cmd *ast_cmd, t_minishell *sh)
{
	t_exec_cmd	*expanded_cmd;

	if (!ast_cmd)
		return (NULL);
	expanded_cmd = gc_malloc(sizeof(t_exec_cmd), sh);
	if (!expanded_cmd)
		return (NULL);
	expanded_cmd->value = NULL;
	expanded_cmd->assigns = NULL;
	expanded_cmd->redirs = NULL;
	expanded_cmd->value = expand_word_arr(ast_cmd->cmd_argv, sh);
	if (ast_cmd->cmd_argv && !expanded_cmd->value)
		return (NULL);
	// in all the cases of NULL i must free smth but dunno yet if gc_free or just free
	expanded_cmd->assigns = expand_word_arr(ast_cmd->assign, sh);
	if (ast_cmd->assign && !expanded_cmd->assigns)
		return (NULL); // misses a free
	expanded_cmd->redirs = expand_redirs(ast_cmd->redirs, sh);
	if (ast_cmd->redirs && !expanded_cmd->redirs)
		return (NULL); // misses a free
	return (expanded_cmd);
}
