/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 16:22:49 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/04 12:18:19 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exec_cmd	*expand_cmd(t_cmd *ast_cmd, t_minishell *sh)
{
	t_exec_cmd	*cmd;

	if (!ast_cmd)
		return (NULL);
	cmd = gc_malloc(sizeof(t_exec_cmd), sh);
	if (!cmd)
		return (NULL);
	cmd->value = NULL;
	cmd->assigns = NULL;
	cmd->redirs = NULL;
	cmd->value = expand_word_arr(ast_cmd->cmd_argv, sh);
	if (ast_cmd->cmd_argv && !cmd->value)
		return (free_exec_cmd(cmd), NULL);
	cmd->assigns = expand_word_arr(ast_cmd->assign, sh);
	if (ast_cmd->assign && !cmd->assigns)
		return (free_exec_cmd(cmd), NULL);
	cmd->redirs = init_expand_redirs(ast_cmd->redirs, sh);
	if (ast_cmd->redirs && !cmd->redirs)
		return (free_exec_cmd(cmd), NULL);
	return (cmd);
}
char	**expand_word_arr(t_word **words, t_minishell *sh)
{
	char	**expanded;
	char	**tmp;
	char	**result;
	int		i;

	if (!words)
		return(NULL);
	i = 0;
	result = NULL;
	while(words[i])
	{
		expanded = expand_one_word_to_arr(words[i], sh);
		if (!expanded)
			return(free_str_arr(result), NULL);
		tmp = ft_arrmerge(result, expanded);
		if(!tmp)
			return(free_str_arr(expanded), free_str_arr(result), NULL);
		result = tmp;
		i++;
	}
	return(result);
}

char	**expand_one_word_to_arr(t_word *word, t_minishell *sh)
{
	char	**word;
	char	**expanded;

	if(word->quote_type == NONE)
	if(word->quote_type == SINGLE)
	if(word->quote_type == DOUBLE)
	if(word->quote_type == MIXED)
	
}

