/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 12:53:24 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "defines.h"

int		extract_env_var(char *env, char **key, char **value);
int		copy_env(t_minishell *minishell, char **envp);
int		add_env_var(t_minishell *minishell, char *key, char *value, int is_set);
int		update_env_var(t_minishell *minishell, char *key, char *new_val);
int		remove_env_var(t_minishell *minishell, char *key);
int		get_shlvl(t_minishell *minishell, int *found);
int		ft_shlvl(t_minishell *minishell);
void	ft_add_history(char *line);

#endif
