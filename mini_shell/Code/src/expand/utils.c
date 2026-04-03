/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 17:14:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/02 17:24:20 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_str_arr(char **arr)
{
	size_t	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	free_exec_redirs(t_exec_redir *redirs)
{
	t_exec_redir	*tmp;

	while (redirs)
	{
		tmp = redirs->next;
		free(redirs->target);
		free(redirs->delimiter);
		free(redirs);
		redirs = tmp;
	}
}

void	free_exec_cmd(t_exec_cmd *cmd)
{
	if (!cmd)
		return ;
	free_str_arr(cmd->value);
	free_str_arr(cmd->assigns);
	free_exec_redirs(cmd->redirs);
	free(cmd);
}
