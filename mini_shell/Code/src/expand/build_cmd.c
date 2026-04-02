/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:33:06 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/02 16:20:55 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


t_exec_cmd *build_cmd_exec(t_cmd	*ast_cmd, t_minishell *sh)
{
	int			i;
	int			j;
	int			len_cmd_argv;
	int			len_cmd_assgin;
	t_exec_cmd	*built_cmd;

	i = 0;
	j= 0;
	built_cmd = gc_malloc(sizeof (t_exec_cmd), sh);
	len_cmd_argv = t_word_arr_len(ast_cmd->cmd_argv);
	len_cmd_assgin = t_word_arr_len(ast_cmd->cmd_argv);
	built_cmd->redirs = build_exec_redir(ast_cmd->redirs, sh);
	while(i < len_cmd_argv)
	{
		
	}
	i = 0;
	while(i < len_cmd_assgin)
	{
		built_cmd->assigns = ast_cmd->assign[i]->value;
		i++;
	}
	return(built_cmd);
}
t_exec_redir	*build_exec_redir(t_ast_redir *ast_redir, t_minishell *sh)
{
	int				i;
	int				len_redir_delim;
	int				len_redir_target;
	t_exec_redir	*built_redir;

	i = 0;
	len_redir_delim = t_word_arr_len(ast_redir->delimiter);
	len_redir_target = t_word_arr_len(ast_redir->target);
	built_redir = gc_malloc(sizeof(t_exec_redir), sh);
	while(i < len_redir_delim)
	{
		built_redir->delimiter[i] = ast_redir->delimiter->value[i];
		i++;
	}
	i = 0;
	while(i < len_redir_target)
	{
		built_redir->target[i] = ast_redir->target->value[i];
		i++;
	}

}
