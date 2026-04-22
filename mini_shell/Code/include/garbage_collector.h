/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:44:41 by jkis              #+#    #+#             */
/*   Updated: 2026/04/18 18:05:32 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_COLLECTOR_H
# define GARBAGE_COLLECTOR_H

# include "minishell.h"

typedef struct s_garbage_collector
{
	t_list	*allocs;
	t_list	*fds;
}	t_garbage;

typedef struct s_minishell	t_minishell;

void	*gc_malloc(size_t size, t_minishell *minishell);
char	*gc_strdup(const char *s, t_minishell *minishell);
char	*gc_strndup(char *str, size_t n, t_minishell *minishell);
char	**gc_split(char const *s, char c, t_minishell *sh);
char	*gc_substr(char const *s, unsigned int start, size_t len,
			t_minishell *minishell);
void	*gc_realloc(void *ptr, size_t old_size, size_t new_size,
			t_minishell *minishell);
void	gc_close(t_minishell *minishell);
void	gc_free(t_minishell *minishell);
void	gc_exit(t_minishell *minishell, const char *error_msg);
//t_list	*ft_lstnew(void *content);
//void	ft_lstadd_front(t_list **alst, t_list *new);
//void	ft_lstclear(t_list **lst, void (*del)(void *));

#endif
