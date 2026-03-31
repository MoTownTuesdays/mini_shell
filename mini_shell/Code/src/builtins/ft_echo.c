/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:15 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:34:28 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

/* do this first
	handle multiple -n (echo -n -n -n) and multiple ns too (-nnnnnn)
	both should just behave like -n*/

int	is_n_option(char *s)
{
	int	i;

	i = 1;
	if (s[i] != '-')
		return (0);
	while (s[i])
	{
		if (s[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	ft_echo(t_minishell *minishell, char **args)
{
	int	i;
	int	n_option;

	i = 0;
	n_option = 0;
	while (args[i] && is_n_option(args[i]))
	{
		i++;
		n_option = 1;
	}
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(" ", 1);
		i++;
	}
	if (n_option == 0)
		ft_putchar_fd("\n", 1);
	return (0); // do something about exit codes here!!!!
}
