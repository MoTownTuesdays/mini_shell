/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:35:49 by jkis              #+#    #+#             */
/*   Updated: 2026/05/16 15:02:04 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*find_env_var(t_minishell *ms, char *key)
{
	t_env	*node;

	node = ms->env_list;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
			return (node);
		node = node->next;
	}
	return (NULL);
}

char	*extract_key(char *str)
{
	char	*key;
	int		i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	key = ft_substr(str, 0, (size_t)(i));
	return (key);
}

char	*extract_value(char *str)
{
	char	*value;
	int		i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	value = ft_substr(str, i + 1, (size_t)(ft_strlen(str) - i - 1));
	return (value);
}

int	handle_export_arg(t_minishell *ms, char *arg)
{
	char	*key;
	char	*value;
	int		ret;

	if (!ft_is_valid_assignment(arg))
	{
		ms_error(INVALID_IDENTIFIER, arg);
		return (1);
	}
	key = extract_key(arg);
	if (!key)
		return (1);
	if (!has_equal(arg))
		ret = export_without_value(ms, key);
	else
	{
		value = extract_value(arg);
		if (!value)
			return (free(key), 1);
		ret = export_with_value(ms, key, value);
		free(value);
	}
	free(key);
	return (ret);
}

int	ft_export(t_minishell *ms, char **args)
{
	int	i;
	int	status;

	i = 1;
	if (!args[i])
		return (sort_print_env(ms));
	status = 0;
	while (args[i])
	{
		if (handle_export_arg(ms, args[i]))
			status = 1;
		i++;
	}
	free_array(ms->env_array);
	ms->env_array = env_to_array(ms);
	return (status);
}
