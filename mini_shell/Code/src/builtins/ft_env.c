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

#include "builtins.h"

/*	after pwd (3.)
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

int	ft_env(t_minishell *minishell)
{
	int		i;
	char	**env;

	i = 0;
	env = minishell->shell_state->env;
	while (env[i])
	{
		ft_putstr_fd(env[i], 1);
		ft_putchar_fd("\n", 1);
		i++;
	}
	return (0);
}