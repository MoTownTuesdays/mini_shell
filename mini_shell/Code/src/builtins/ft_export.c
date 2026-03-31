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

#include "builtins.h"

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

ft_is_valid_assignment


int	ft_export(t_minishell *minishell, char **args)
{
	int		i;
	char	**env;

	i = 1;
	env = minishell->shell_state->env;
	if (!args[1])
		ft_env_alphabetise(minishell);
	while (args[i])
	{
		if (!ft_is_valid_assignment(args[i]))
			//error exit
		if (ft_is_in_env(args[i]))
			replace_entry(args[i], env);
		else
			add_entry(args[i], env);
		i++;
	}
	return (0);
}