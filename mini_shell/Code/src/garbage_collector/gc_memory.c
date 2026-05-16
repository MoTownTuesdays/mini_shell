/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_memory.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:43:07 by jkis              #+#    #+#             */
/*   Updated: 2026/05/16 20:36:11 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*gc_malloc(size_t size, t_minishell *ms)
{
	void	*ptr;
	t_list	*node;

	ptr = malloc(size);
	if (!ptr)
	{
		errno = ENOMEM;
		perror("minishell");
		ms_cleanup(ms);
		exit(ENOMEM);
	}
	node = ft_lstnew(ptr);
	if (!node)
	{
		errno = ENOMEM;
		perror("minishell");
		free(ptr);
		ms_cleanup(ms);
		exit(ENOMEM);
	}
	ft_lstadd_front(&ms->garbage, node);
	return (ptr);
}

void	gc_cleanup(t_minishell *ms)
{
	ft_lstclear(&ms->garbage, free);
	ms->garbage = NULL;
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
