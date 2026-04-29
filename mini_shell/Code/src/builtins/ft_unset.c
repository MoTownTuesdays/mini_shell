/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:36:19 by jkis              #+#    #+#             */
/*   Updated: 2026/04/27 16:26:01 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	after cd (6.)
	with no opions
	unset values and attributes of variables and functions
	Each variable or function specified by name shall be unset
*/

#include "builtins.h"

int	ft_unset(t_minishell *ms, char **args)
{
	int	i;

	i = 1;
	while (args[i])
	{
		remove_env_var(ms, args[i]);
		remove_local_var(ms, args[i]);
		i++;
	}
	ms->env_array = env_to_array(ms);
	return (0);
}
