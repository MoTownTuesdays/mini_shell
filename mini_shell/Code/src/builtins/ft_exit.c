/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:37:04 by jkis              #+#    #+#             */
/*   Updated: 2026/05/17 17:10:24 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_exit(t_minishell *ms, char **args)
{
	long	exit_code;
	int		error;

	ft_putendl_fd("exit", 1);
	if (!args[1])
		exit_code = ms->last_exit_status;
	else
	{
		error = handle_exit_args(args, &exit_code);
		if (error)
			return (error);
		exit_code = ((exit_code % 256) + 256) % 256;
	}
	ms_cleanup(ms);
	close(STDIN_FILENO);
	// ADDED: silence Valgrind --track-fds on shell exit
	close(STDOUT_FILENO);
	// ADDED: shell is exiting, safe to close
	exit(exit_code);
	return (0);
}

int	ft_atol_safe(const char *nptr, long *result)
{
	unsigned long	num;
	int				sign;
	int				digit;

	num = 0;
	sign = 1;
	if (!*nptr)
		return (0);
	while (ft_isspace(*nptr))
		nptr++;
	handle_sign(&nptr, &sign);
	if (!ft_isdigit(*nptr))
		return (1);
	while (ft_isdigit(*nptr))
	{
		digit = *nptr - '0';
		if (check_overflow(num, digit, sign))
			return (1);
		num = num * 10 + digit;
		nptr++;
	}
	*result = num * sign;
	return (0);
}

int	check_overflow(unsigned long num, int digit, int sign)
{
	if (sign == 1)
	{
		if (num > (LONG_MAX / 10))
			return (1);
		else if (num == LONG_MAX / 10 && digit > LONG_MAX % 10)
			return (1);
	}
	else
	{
		if (num > ((unsigned long)LONG_MAX + 1) / 10)
			return (1);
		else if (num == ((unsigned long)LONG_MAX + 1) / 10
			&& (unsigned long)digit > ((unsigned long)LONG_MAX + 1) % 10)
			return (1);
	}
	return (0);
}

int	handle_exit_args(char **args, long *exit_code)
{
	if (ft_atol_safe(args[1], exit_code))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		return (2);
	}
	if (args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (2);
	}
	return (0);
}

void	handle_sign(const char **nptr, int *sign)
{
	if (**nptr == '-' || **nptr == '+')
	{
		if (**nptr == '-')
			*sign = -1;
		(*nptr)++;
	}
}
