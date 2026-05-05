/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:44:41 by jkis              #+#    #+#             */
/*   Updated: 2026/05/05 16:57:17 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_COLLECTOR_H
# define GARBAGE_COLLECTOR_H

# include "minishell.h"

// Garbage collecter
typedef struct s_garbage_collector
{
	t_list	*allocs;
	t_list	*fds;
}	t_garbage;

void	*gc_malloc(size_t size, t_minishell *ms);
char	*gc_strdup(const char *s, t_minishell *ms);
char	*gc_strndup(char *str, size_t n, t_minishell *ms);
char	**gc_split(char const *s, char c, t_minishell *ms);
char	*gc_substr(char const *s, unsigned int start, size_t len,
			t_minishell *ms);
void	*gc_realloc(void *ptr, size_t old_size, size_t new_size,
			t_minishell *ms);
void	gc_close(t_minishell *ms);
void	gc_free(t_minishell *ms);
void	gc_exit(t_minishell *ms, const char *error_msg);

#endif
