/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:15 by jkis              #+#    #+#             */
/*   Updated: 2026/06/08 12:36:26 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_n_option(char *s)
{
	int	i;

	if (s[0] != '-')
		return (0);
	i = 1;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	ft_echo(t_minishell *ms, char **args)
{
	int	i;
	int	n_option;

	i = 1;
	n_option = 0;
	(void)ms;
	while (args[i] && is_n_option(args[i]))
	{
		n_option = 1;
		i++;
	}
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(MS_SPACE, 1);
		i++;
	}
	if (n_option == 0)
		ft_putchar_fd(MS_NEWLINE, 1);
	return (0);
}
