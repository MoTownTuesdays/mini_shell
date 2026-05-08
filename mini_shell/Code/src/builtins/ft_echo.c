/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:15 by jkis              #+#    #+#             */
/*   Updated: 2026/05/08 17:13:09 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* do this first
	handle multiple -n (echo -n -n -n) and multiple ns too (-nnnnnn)
	both should just behave like -n*/

#include "minishell.h"

int	is_n_option(char *s)
{
	int	i;

	//i = 0;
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
		//i++;
		n_option = 1;
		i++;
	}
	//i++;
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(SPACE, 1);
		i++;
	}
	if (n_option == 0)
		ft_putchar_fd(NEWLINE, 1);
	return (0); // do something about exit codes here!!!!
}
