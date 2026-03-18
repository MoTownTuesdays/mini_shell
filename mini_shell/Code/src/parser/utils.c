/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 19:38:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/16 17:25:22 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_input_size(t_token *input)
{
	int	size;

	size = 0;
	while (input)
	{
		size++;
		input = input->next;
	}
	return (size);
}
void	redir_add_back(t_ast_redir **list, t_ast_redir *new)
{
	t_ast_redir	*tmp;

	if(!list || !new)
		return ;
	if(!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while(tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}
