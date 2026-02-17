/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:43:07 by jkis              #+#    #+#             */
/*   Updated: 2026/01/20 12:43:51 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	gc_free(t_minishell *minishell)
{
	ft_lstclear(&minishell->garbage->allocs, free);
}

void	gc_close(t_minishell *minishell)
{
	t_list	*current;
	int		fd;

	current = minishell->garbage->fds;
	while (current)
	{
		fd = *(int *)current->content;
		close(fd);
		current = current->next;
	}
	ft_lstclear(&minishell->garbage->fds, free);
}

void	gc_exit(t_minishell *minishell, const char *error_msg)
{
	if (error_msg)
		perror(error_msg);
	else
		perror("minishell garbage collector error");
	gc_free(minishell);
	gc_close(minishell);
	exit(EXIT_FAILURE);
}
