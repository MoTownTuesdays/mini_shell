/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:44:41 by jkis              #+#    #+#             */
/*   Updated: 2026/05/12 19:16:06 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_COLLECTOR_H
# define GARBAGE_COLLECTOR_H

# include "defines.h"

void	*gc_malloc(size_t size, t_minishell *ms);
char	*gc_strdup(const char *s, t_minishell *ms);
char	*gc_strndup(char *str, size_t n, t_minishell *ms);
char	**gc_split(char const *s, char c, t_minishell *ms);
char	*gc_substr(char const *s, unsigned int start, size_t len,
			t_minishell *ms);
void	*gc_realloc(void *ptr, size_t old_size, size_t new_size,
			t_minishell *ms);
char	*gc_strjoin(char const *s1, char const *s2, t_minishell *ms);
void	gc_close(t_minishell *ms);
void	gc_free(t_minishell *ms);
void	gc_exit(t_minishell *ms, const char *error_msg);
char	**gc_arradd(char **array, char *str, t_minishell *ms);
char	**gc_arrmerge(char **dst, char **src, t_minishell *ms);
void	*gc_calloc(size_t nmemb, size_t size, t_minishell *ms);


#endif
