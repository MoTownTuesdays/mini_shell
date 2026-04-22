/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:35:49 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:36:01 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	last (7.)
	with no options
	set the export attribute for variables
	The shell shall give the export attribute to the variables  correspond‐
       ing  to  the specified names, which shall cause them to be in the envi‐
       ronment of subsequently executed commands. If the name of a variable is
       followed  by  =word,  then  the  value of that variable shall be set to
       word.
	with no arguments, print environment (so like env?) -> 
	but needs to be alphabetical!!!!

	otherwise add envir variable or update existing ones



	if no argument, call env (?)
	otherwise add to our env list or update(the one we copied and stored)
	needs to be alphabetical?? - no, unless ran without args

	make sure it's valid
*/

#include "builtins.h"

t_env	*find_env_var(t_minishell *minishell, char *key)
{
	t_env	*node;

	node = minishell->env;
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

int	handle_export_arg(t_minishell *minishell, char *arg)
{
	char	*key;
	char	*value;
	int		ret;

	if (!ft_is_valid_assignment(arg))
	{
		ft_putstr_fd("minishell: export: invalid identifier\n", 2);
		return (1);
	}
	key = extract_key(arg);
	if (!key)
		return (1);
	if (!has_equal(arg))
		ret = export_without_value(minshell, key);
	else
	{
		value = extract_value(arg);
		if (!value)
			return (free(key), 1);
		ret = export_with_value(minishell, key, value);
		free(value);
	}
	free(key);
	return (ret);
}

int	ft_export(t_minishell *minishell, char **args)
{
	int	i;
	int	status;

	if (!args[i])
		return (sort_print_env(minishell));
	i = 1;
	status = 0;
	while (args[i])
	{
		if (handle_export_arg(minishell, args[i]))
			status = 1;
		i++;
	}
	minishell->envp = env_to_array(minishell);
	return (status);
}
