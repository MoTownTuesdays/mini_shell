/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:38:23 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:39:10 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"

int	ft_pwd(t_minishell *minishell);
int	ft_echo(t_minishell *minishell, char **args);
int	is_n_option(char *s);
int	ft_env(t_minishell *minishell);
int	ft_cd(t_minishell *minishell);
int	ft_exit(t_minishell *minishell, int	exit_code);
int	ft_unset(t_minishell *minishell);
int	ft_export(t_minishell *minishell);

#endif