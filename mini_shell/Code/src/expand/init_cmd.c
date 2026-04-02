/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 16:22:49 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/02 16:57:44 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exec_redir	*init_exec_cmd(t_cmd *ast_cmd, t_minishell *sh)

{
	int			i;
	size_t		len_cmd_argv;
	size_t		len_assign;
	t_exec_cmd	*cmd;

	i = 0;
	len_cmd_argv = t_word_arr_len(ast_cmd->cmd_argv);
	len_assign = t_word_arr_len(ast_cmd->assign);
	cmd = gc_malloc(sizeof(t_exec_cmd), sh);
	if (!cmd)
		return(MALLOC_FAIL);
	cmd->value = gc_malloc(sizeof(char *) * len_cmd_argv, sh);
	if (!cmd->value)
		return(MALLOC_FAIL);
	while(ft_strlen(ast_cmd->cmd_argv[i]->value))
	{
		cmd->value[i] = gc_malloc;
	}
	cmd->assigns = gc_malloc(sizeof(char *) * len_assign, sh);
	if (!cmd->assigns)
		return(MALLOC_FAIL);
	return(cmd);
}

t_exec_cmd	*init_exec_redirs(size_t len_target, size_t len_delim,
								t_minishell *sh)
{

}
