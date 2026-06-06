/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:59:16 by jkis              #+#    #+#             */
/*   Updated: 2026/06/06 17:18:56 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "defines.h"

int		is_n_option(char *s);
int		ft_echo(t_minishell *ms, char **args);
int		ft_pwd(t_minishell *ms);
int		ft_env(t_minishell *ms);
int		ft_atol_safe(const char *nptr, long *result);
int		check_overflow(unsigned long num, int digit, int sign);
int		handle_exit_args(char **args, long *exit_code);
void	handle_sign(const char **nptr, int *sign);
int		is_valid_identifier(char *str);
int		ft_exit(t_minishell *ms, char **args);
t_env	**copy_env_to_array(t_minishell *ms, int count);
void	sort_env_array(t_env **array, int count);
void	print_env_array(t_env **array, int count);
int		sort_print_env(t_minishell *ms);
t_env	*find_env_var(t_minishell *ms, char *key);
char	*extract_key(char *str);
char	*extract_value(char *str);
int		export_without_value(t_minishell *ms, char *key);
int		export_with_value(t_minishell *ms, char *key, char *value);
int		has_equal(char *str);
int		handle_export_arg(t_minishell *ms, char *arg);
int		ft_export(t_minishell *ms, char **args);
int		ft_unset(t_minishell *ms, char **args);
char	*get_cd_path(t_minishell *ms, char **args);
int		update_pwd(t_minishell *ms, char *old_pwd);
int		ft_cd(t_minishell *ms, char **args);
t_var	*find_local_var(t_minishell *ms, char *name);
int		update_local_var(t_minishell *ms, char *name, char *new_value);
int		remove_local_var(t_minishell *ms, char *name);
int		add_local_var(t_minishell *ms, char *name, char *value);

#endif
