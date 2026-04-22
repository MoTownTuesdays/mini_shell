/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:36:19 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:36:33 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	after cd (6.)
	with no opions
	unset values and attributes of variables and functions
	Each variable or function specified by name shall be unset
*/

#include "builtins.h"

int	ft_unset(t_minishell *minishell, char **args)
{
	int	i;

	i = 1;
	while (args[i])
	{
		remove_env_var(minishell, args[i]);
		remove_local_var(minishell, args[i]);
		i++;
	}
	minishell->envp = env_to_array(minishell);
	return (0);
}
