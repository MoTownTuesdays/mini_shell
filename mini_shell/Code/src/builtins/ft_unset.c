/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:36:19 by jkis              #+#    #+#             */
/*   Updated: 2026/05/16 15:02:34 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_unset(t_minishell *ms, char **args)
{
	int	i;

	i = 1;
	while (args[i])
	{
		if (!ft_is_valid_assignment(args[i]) || ft_strchr(args[i], '='))
		{
			ms_error(INVALID_IDENTIFIER, args[i]);
			return (1);
		}
		remove_env_var(ms, args[i]);
		remove_local_var(ms, args[i]);
		i++;
	}
	free_array(ms->env_array);
	ms->env_array = env_to_array(ms);
	return (0);
}
