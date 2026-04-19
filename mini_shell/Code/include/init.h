/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 16:21:27 by jkis              #+#    #+#             */
/*   Updated: 2026/04/17 16:22:23 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H

# include "minishell.h"

int		extract_env_var(char *env, char **key, char **value);
int		copy_env(t_minishell *minishell, char **envp);
int		add_env_var(t_minishell *minishell, char *key, char *value, int is_set);
int		update_env_var(t_minishell *minishell, char *key, char *new_val);
int		remove_env_var(t_minishell *minishell, char *key);
int		get_shlvl(t_minishell *minishell, int *found);
int		ft_shlvl(t_minishell *minishell);
void	ft_add_history(char *line);

#endif
