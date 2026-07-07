/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 23:01:13 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 22:00:20 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**get_paths(t_minishell *ms)
{
	char	**envp;
	char	**paths;
	char	*tmp;
	int		i;

	envp = ms->env_array;
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			break ;
		i++;
	}
	if (!envp[i])
		return (NULL);
	tmp = gc_substr(envp[i], 5, ft_strlen(envp[i]) - 5, ms);
	paths = gc_split(tmp, ':', ms);
	return (paths);
}

char	*get_abs_path(char *cmd, char **paths, t_minishell *ms)
{
	char	*path;
	char	*tmp;
	int		i;

	if (!cmd || !*cmd || !paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		tmp = gc_strjoin(paths[i], "/", ms);
		path = gc_strjoin(tmp, cmd, ms);
		if (access(path, X_OK) == 0)
			return (path);
		i++;
	}
	return (NULL);
}

void	child_exit(int status, t_minishell *ms)
{
	if (ms)
	{
		gc_cleanup(ms);
		clear_env(ms);
		rl_clear_history();
	}
	close(STDIN_FILENO);
	close(STDOUT_FILENO);
	exit(status);
}

int	wait_child(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	interactive_signal(false);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT)
			ft_putstr_fd("Quit: 3", 2);
		write(2, "\n", 1);
		return (128 + WTERMSIG(status));
	}
	return (1);
}
