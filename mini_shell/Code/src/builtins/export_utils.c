/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:03:52 by jkis              #+#    #+#             */
/*   Updated: 2026/04/18 17:04:09 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

t_env	**copy_env_to_array(t_minishell *minishell, int count)
{
	t_env	*node;
	t_env	**array;
	int		i;

	array = malloc(sizeof(t_env *) * count);
	node = minishell->env;
	i = 0;
	while (node)
	{
		array[i] = node;
		i++;
		node = node->next;
	}
	return (array);
}

void	sort_env_array(t_env **array, int count)
{
	int		i;
	int		j;
	t_env	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - 1 - i)
		{
			if (ft_strcmp(array[j]->key, array[j + 1]->key) > 0)
			{
				tmp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

void	print_env_array(t_env **array, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(array[i]->key, 1);
		if (array[i]->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(array[i]->value, 1);
			ft_putstr_fd("\"", 1);
		}
		ft_putchar_fd('\n', 1);
		i++;
	}
}

int	sort_print_env(t_minishell *minishell)
{
	t_env	*node;
	int		count;
	t_env	**array;

	node = minishell->env;
	count = 0;
	while (node)
	{
		count++;
		node = node->next;
	}
	array = copy_env_to_array(minishell, count);
	if (!array)
		return (1);
	sort_env_array(array, count);
	print_env_array(array, count);
	free(array);
	return (0);
}
