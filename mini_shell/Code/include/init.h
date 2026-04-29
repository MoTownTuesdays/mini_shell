/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:21:27 by jkis              #+#    #+#             */
/*   Updated: 2026/04/27 16:24:15 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H

# include "minishell.h"

int		extract_env_var(char *env, char **key, char **value);
int		copy_env(t_minishell *ms, char **envp);
int		add_env_var(t_minishell *ms, char *key, char *value, int is_set);
int		update_env_var(t_minishell *ms, char *key, char *new_val);
int		remove_env_var(t_minishell *ms, char *key);
int		get_shlvl(t_minishell *ms, int *found);
int		ft_shlvl(t_minishell *ms);
void	ft_add_history(char *line);

#endif
