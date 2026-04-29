/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 18:55:37 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 12:08:44 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	export_without_value(t_minishell *minishell, char *key)
{
	t_var	*local;

	local = find_local_var(minishell, key);
	if (local)
	{
		local->is_exported = true;
		if (find_env_var(minishell, key))
			return (update_env_var(minishell, key, 
					local->value, local->value != NULL));
		return (add_env_var(minishell, key, 
				local->value, local->value != NULL));
	}
	if (find_env_var(minishell, key))
		return (0);
	return (add_env_var(minishell, key, NULL, 0));
}

int	export_with_value(t_minishell *minishell, char *key, char *value)
{
	t_var	*local;

	local = find_local_var(minishell, key);
	if (local)
	{
		local->is_exported = true;
		update_local_var(minishell, key, value);
		if (find_env_var(minishell, key))
			return (update_env_var(minishell, key, value));
		return (add_env_var(minishell, key, value, 1));
	}
	if (find_env_var(minishell, key))
		return (update_env_var(minishell, key, value));
	return (add_env_var(minishell, key, value, 1));
}

int	has_equal(char *str)
{
	while (*str)
	{
		if (*str == '=')
			return (1);
		str++;
	}
	return (0);
}
