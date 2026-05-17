/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/05/17 17:36:07 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "defines.h"
# include "lexer.h"
# include "parser.h"
# include "expansion.h"
# include "builtins.h"
# include "execution.h"
# include "garbage_collector.h"
# include "signals.h"
# include "errors.h"
# include "libft.h"
# include "heredoc.h"

// this is here to to tell other .c file that
// this variable exists somewhere else

extern volatile sig_atomic_t	g_signal;

int		extract_env_var(char *env, char **key, char **value);
t_env	*copy_env(t_minishell *minishell, char **envp);
int		add_env_var(t_minishell *minishell, char *key, char *value, int is_set);
int		update_env_var(t_minishell *minishell, char *key, char *new_val);
int		remove_env_var(t_minishell *minishell, char *key);
int		get_shlvl(t_minishell *minishell, int *found);
int		ft_shlvl(t_minishell *minishell);
void	init_ms(t_minishell *ms, char **envp);
void	get_input(t_minishell *ms);
void	ms_cleanup(t_minishell *ms);
void	clear_env(t_minishell *ms);
void	free_env_list(t_env **env);
void	free_var_list(t_var **var);
void	free_array(char **arr);
void	main_loop(t_minishell *ms);

#endif
