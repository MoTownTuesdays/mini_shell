/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:37:04 by jkis              #+#    #+#             */
/*   Updated: 2026/05/05 16:27:42 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

#include "builtins.h"
#include "garbage_collector.h"

int	ft_exit(t_minishell *ms, char **args)
{
	long	exit_code;

	if (!args[1])
		exit_code = ms->last_exit_status;
	else if (ft_isnumeric(args[1]))
	{
		ft_putstr_fd("minishell: exit: numeric argument required\n", 2);
		exit_code = 2;
	}
	else
	{
		exit_code = ft_atol(args[1]);
		if (args[2])
		{
			ft_putstr_fd("minishell: exit: too many arguments\n", 2);
			return (1);
		}
		exit_code = ((exit_code % 256) + 256) % 256;
	}
	ft_putendl_fd("exit", 1);
	gc_exit(ms, error_msg); //how to add error msg and what here -> do we need to redo?
	exit(exit_code);
	return (0);
}
long	ft_atol(const char *nptr)
{
	long	num;
	long	sign;

	num = 0;
	sign = 1;
	if (!*nptr)
		return (0);
	while (*nptr == 32 || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	if (*nptr == 43 || *nptr == 45)
	{
		if (*nptr == 45)
			sign = -1;
		nptr++;
	}
	while (*nptr >= 48 && nptr <= 57)
	{
		num = num * 10 + (*nptr - '0');
		nptr++;
	}
	return (num * sign);
}
int	ft_isnumeric(const char *str)
{
	if (*str == '+' || *str == '-')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}