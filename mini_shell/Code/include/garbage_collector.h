/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:44:41 by jkis              #+#    #+#             */
/*   Updated: 2026/02/10 16:45:25 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_COLLECTOR_H
# define GARBAGE_COLLECTOR_H

# include "minishell.h"

typedef struct s_list		t_list;

typedef struct s_garbage {
	t_list	*allocs;
	t_list	*fds;
}	t_garbage;

typedef struct s_minishell	t_minishell;

void	*gc_malloc(size_t size, t_minishell *minishell);
char	*gc_strdup(const char *s, t_minishell *minishell);
char	*gc_strndup(char *str, size_t n, t_minishell *minishell);
void	gc_close(t_minishell *minishell);
void	gc_free(t_minishell *minishell);
void	gc_exit(t_minishell *minishell, const char *error_msg);
//t_list	*ft_lstnew(void *content);
//void	ft_lstadd_front(t_list **alst, t_list *new);
//void	ft_lstclear(t_list **lst, void (*del)(void *));

#endif