/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:35:21 by jkis              #+#    #+#             */
/*   Updated: 2026/04/27 16:24:15 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	do this next, after echo (2.)

	use getcwd()
	Print the full filename of the current working directory.
	with no opions
	how exactly do we get the name of the directory, which function
	->	char *getcwd(char *buf, size_t size)
		troubleshooing that
			if pathname > size, return NULL, errno set to ERANGE
		getcwd mallocs so we need to add to gc and free after
*/

#include "builtins.h"

int	ft_pwd(t_minishell *ms)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (1);
	ft_putstr_fd(cwd, 1);
	free (cwd);
	return (0); //exit codes?!!
}
