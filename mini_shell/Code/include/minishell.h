/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/05/08 16:04:46 by kisjulia         ###   ########.fr       */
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

volatile sig_atomic_t g_signal;


int		extract_env_var(char *env, char **key, char **value);
t_env	*copy_env(t_minishell *minishell, char **envp); //changed from int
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
int  run_builtin_with_assigns(t_exec_cmd *cmd, t_minishell *ms);	//only for debugging


#endif
