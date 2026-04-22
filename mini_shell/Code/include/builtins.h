/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:59:16 by jkis              #+#    #+#             */
/*   Updated: 2026/04/18 16:59:54 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"

int		is_n_option(char *s);
int		ft_echo(t_minishell *minishell, char **args);
int		ft_pwd(t_minishell *minishell);
int		ft_env(t_minishell *minishell);
long	ft_atol(conts char *nptr);
int		ft_isnumeric(const char *str);
int		ft_exit(t_minishell *minishell, char **args);
t_env	**copy_env_to_array(t_minishell *minishell, int count);
void	sort_env_array(t_env **array, int count);
void	print_env_array(t_env **array, int count);
int		sort_print_env(t_minishell *minishell);
t_env	*find_env_var(t_minishell *minishell, char *key);
char	*extract_key(char *str);
char	*extract_value(char *str);
int		export_without_value(t_minishell *minishell, char *key);
int		export_with_value(t_minishell *minishell, char *key, char *value);
int		has_equal(char *str);
int		handle_export_arg(t_minishell *minishell, char *arg);
int		ft_export(t_minishell *minishell, char **args);
int		ft_unset(t_minishell *minishell, char **args);
char	*get_cd_path(t_minishell *minishell, char **args);
int		update_pwd(t_minishell *minishell, char *old_pwd);
int		ft_cd(t_minishell *minishell, char **args);

#endif
