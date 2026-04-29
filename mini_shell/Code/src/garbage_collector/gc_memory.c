/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_memory.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:43:07 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 12:16:03 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "garbage_collector.h"

void	*gc_malloc(size_t size, t_minishell *minishell)
{
	void	*ptr;
	t_list	*node;

	ptr = malloc(size);
	if (!ptr)
		gc_exit(minishell, "malloc");
	node = ft_lstnew(ptr);
	if (!node)
	{
		free(ptr);
		gc_exit(minishell, "malloc");
	}
	ft_lstadd_front(&minishell->garbage->allocs, node);
	return (ptr);
}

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
void	*gc_realloc(void *ptr, size_t old_size, size_t new_size,
			t_minishell *minishell)
{
	void	*new_ptr;

	if (!ptr)
		return (gc_malloc(new_size, minishell));
	if (new_size == 0)
		return (0);
	new_ptr = gc_malloc(new_size, minishell);
	if (!new_ptr)
		return (NULL);
	if (old_size > new_size)
		ft_memcpy(new_ptr, ptr, new_size);
	else
		ft_memcpy(new_ptr, ptr, old_size);
	free(ptr);
	return (new_ptr);
}