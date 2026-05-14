/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:59 by jkis              #+#    #+#             */
/*   Updated: 2026/05/14 16:06:01 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_cd_path(t_minishell *ms, char **args)
{
	if (!args[1])
	{
		if (find_env_var(ms, "HOME"))
			return (find_env_var(ms, "HOME")->value);
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		return (NULL);
	}
	return (args[1]);
}

int	update_pwd(t_minishell *ms, char *old_pwd)
{
	char	cwd[PATH_MAX];
	int		ret;

	if (!getcwd(cwd, PATH_MAX))
		return (1);
	if (find_env_var(ms, "OLDPWD"))
		ret = update_env_var(ms, "OLDPWD", old_pwd);
	else
		ret = add_env_var(ms, "OLDPWD", old_pwd, 1);
	if (ret)
		return (1);
	if (find_env_var(ms, "PWD"))
		return (update_env_var(ms, "PWD", cwd));
	return (add_env_var(ms, "PWD", cwd, 1));
}

int	ft_cd(t_minishell *ms, char **args)
{
	char	*path;
	char	old_pwd[PATH_MAX];

	if (args[1] && args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (1);
	}
	path = get_cd_path(ms, args);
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
	return (update_pwd(ms, old_pwd));
}
