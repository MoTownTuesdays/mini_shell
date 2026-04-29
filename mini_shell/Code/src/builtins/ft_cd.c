/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:59 by jkis              #+#    #+#             */
/*   Updated: 2026/04/29 12:05:09 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*	
after exit (5.)
	"cd with only a relative or absolute path"
	use chdir()? also opendir readdir, closedir 

	cd changes the cwd of your shell process itself, not a child. This is why it must be a builtin — a child process can't change the parent's directory.
After a successful cd, you need to update PWD and OLDPWD in your environment. OLDPWD gets the old value of PWD, then PWD gets the new path.
cd with no arguments should go to HOME. Check your env for it; error if it's unset.
The path you store in PWD should be the logical path (what the user typed, resolved), not necessarily the fully resolved symlink path — bash doesn't resolve symlinks in PWD automatically.
	*/

#include "builtins.h"

char	*get_cd_path(t_minishell *minishell, char **args)
{
	if (!args[1])
	{
		if (find_env_var(minishell, "HOME"))
			return (find_env_var(minishell, "HOME")->value);
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		return (NULL);
	}
	return (args[1]);
}

int	update_pwd(t_minishell *minishell, char *old_pwd)
{
	char	cwd[PATH_MAX];
	int		ret;

	if (!getcwd(cwd, PATH_MAX))
		return (1);
	if (find_env_var(minishell, "OLDPWD"))
		ret = update_env_var(minishell, "OLDPWD", old_pwd);
	else
		ret = add_env_var(minishell, "OLDPWD", old_pwd, 1);
	if (ret)
		return (1);
	if (find_env_var(minishell, "PWD"))
		return (update_env_var(minishell, "PWD", cwd));
	return (add_env_var(minishell, "PWD", cwd, 1));
}

int	ft_cd(t_minishell *minishell, char **args)
{
	char	*path;
	char	old_pwd[PATH_MAX];

	if (args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (1);
	}
	path = get_cd_path(minishell, args);
	if (!path)
		return (1);
	if (!getcwd(old_pwd, PATH_MAX))
		return (1);
	if (chdir(path) == -1)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(path, 2);
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(strerror(errno), 2);
		ft_putchar_fd('\n', 2);
		return (1);
	}
	return (update_pwd(minishell, old_pwd));
}
