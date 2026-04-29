/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_memory.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:43:07 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 13:01:13 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "garbage_collector.h"

void	*gc_malloc(size_t size, t_minishell *ms)
{
	void	*ptr;
	t_list	*node;

	ptr = malloc(size);
	if (!ptr)
		gc_exit(ms, "malloc");
	node = ft_lstnew(ptr);
	if (!node)
	{
		free(ptr);
		gc_exit(ms, "malloc");
	}
	ft_lstadd_front(&ms->garbage->allocs, node);
	return (ptr);
}

void	gc_free(t_minishell *ms)
{
	ft_lstclear(&ms->garbage->allocs, free);
}

void	gc_close(t_minishell *ms)
{
	t_list	*current;
	int		fd;

	current = ms->garbage->fds;
	while (current)
	{
		fd = *(int *)current->content;
		close(fd);
		current = current->next;
	}
	ft_lstclear(&ms->garbage->fds, free);
}

void	gc_exit(t_minishell *ms, const char *error_msg)
{
	if (error_msg)
		perror(error_msg);
	else
		perror("minishell garbage collector error");
	gc_free(ms);
	gc_close(ms);
	exit(EXIT_FAILURE);
}
void	*gc_realloc(void *ptr, size_t old_size, size_t new_size,
			t_minishell *ms)
{
	void	*new_ptr;

	if (!ptr)
		return (gc_malloc(new_size, ms));
	if (new_size == 0)
		return (0);
	new_ptr = gc_malloc(new_size, ms);
	if (!new_ptr)
		return (NULL);
	if (old_size > new_size)
		ft_memcpy(new_ptr, ptr, new_size);
	else
		ft_memcpy(new_ptr, ptr, old_size);
	free(ptr);
	return (new_ptr);
}