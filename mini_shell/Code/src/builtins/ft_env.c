/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:36:45 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:36:56 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	
after pwd (3.)
	no options or arguments
	Set each NAME to VALUE in the environment and run COMMAND.
	print all environment variables (those that have a value, one per line)
	
	
	at startup, before anything, we need to make a copy of env (char **), 
	stored in the shell struct
	-> this should be outside of the gc, since it needs to survive 
	multiple calls, unlike most of the structs we set up separately for every command line

	need to separately clean it up when exiting the shell!!!!!

	make some env helpers, for iterating through, something like getenv
	we just need to iterate and print every char *, eassssyy

	*/

#include "builtins.h"

int	ft_env(t_minishell *minishell)
{
	t_env	*node;
	char	*env_line;
	char	*tmp;

	node = minishell->env;
	while (node)
	{
		if (node->is_set)
		{
			tmp = ft_strjoin(node->key, "=");
			if (!tmp)
				return (1);
			if (!node->value)
				env_line = ft_strjoin(tmp, "");
			else
				env_line = ft_strjoin(tmp, node->value);
			free(tmp);
			if (!env_line)
				return (1);
			ft_putendl_fd(env_line, 1);
			free(env_line);
		}
		node = node->next;
	}
	return (0);
}
