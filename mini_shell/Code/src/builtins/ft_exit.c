/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:37:04 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:37:14 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

/*	after env  (4.)
	can take one numeric argument, that will be the exit code.
	
	it needs to terminate the shell process -> how exactly do we 
	do that? 
	subshells? -> how exactly to handle those

	exit codes!!!!!


	run full cleanup - fds, mallocs
	then exit()
	 erminates the shell. Key concepts:

With no argument — exit with the value of last_exit_code (whatever $? currently holds)
With one numeric argument — exit with that value, truncated to 8 bits (% 256)
With a non-numeric argument — print an error, set exit code to 2, then exit
With more than one argument — print an error, set exit code to 1, and do not exit. The shell keeps running.
Before exiting, your full cleanup should run — free memory, close fds, restore terminal state. Don't call exit() raw.*/

int	ft_exit(t_minishell *minishell, int exit_code)
{
	if (!isalnum(exit_code))
		//error exit
	if (exit_code < 0)
		exit_code = 256 - (exit_code % 256);
	else
		exit_code = exit_code % 256;
	gc_exit(minishell, error_msg); //how to add error msg and what here -> do we need to redo?
	minishell->last_exit_code = exit_code;
	exit();
	return (0);
}