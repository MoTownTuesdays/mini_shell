/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 18:55:37 by jkis              #+#    #+#             */
/*   Updated: 2026/06/08 12:14:52 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	export_without_value(t_minishell *ms, char *key)
{
	t_var	*local;

	local = find_local_var(ms, key);
	if (local)
	{
		local->is_exported = true;
		if (find_env_var(ms, key))
			return (update_env_var(ms, key, local->value));
		return (add_env_var(ms, key,
				local->value, local->value != NULL));
	}
	if (find_env_var(ms, key))
		return (0);
	return (add_env_var(ms, key, NULL, 0));
}

int	export_with_value(t_minishell *ms, char *key, char *value)
{
	t_var	*local;

	local = find_local_var(ms, key);
	if (local)
	{
		local->is_exported = true;
		update_local_var(ms, key, value);
		if (find_env_var(ms, key))
			return (update_env_var(ms, key, value));
		return (add_env_var(ms, key, value, 1));
	}
	if (find_env_var(ms, key))
		return (update_env_var(ms, key, value));
	return (add_env_var(ms, key, value, 1));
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

int	is_valid_identifier(char *str)
{
	int	i;

	i = 0;
	while (str[i] == '"' || str[i] == '\'')
		i++;
	if (str[i] != '_' && !ft_isalpha(str[i]))
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '"' || str[i] == '\'')
			break ;
		else if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}
