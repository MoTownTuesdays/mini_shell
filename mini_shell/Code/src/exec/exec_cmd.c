/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 17:46:19 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/10 21:47:34 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_cmd(t_exec_cmd *cmd, t_minishell *ms)
{
	if (ms->in_child == true)
		return (exec_in_child(cmd, ms));
	else
		return (exec_fork(cmd, ms));
}


int	exec_in_child(t_exec_cmd *cmd, t_minishell *ms)
{
	char	*abs_path;
	char	**paths;

	if (handle_redirs(cmd->redirs) == 1)
		exit(1);
	/* if (is_builtin(cmd) == true)
		exit(run_builtin(cmd, ms)); */    ///commented out only for debugging!!
	if (is_builtin(cmd) == true)
	{
    // temporarily override env for duration of builtin
    	char **saved = ms->env_array;
   	 	ms->env_array = handle_assigns(ms, cmd);
    	//int ret = run_builtin(cmd, ms);     //commented out for debugging
		int ret = run_builtin_with_assigns(cmd, ms);
		//end
    	ms->env_array = saved;
    	exit(ret);
	}
	paths = get_paths(ms);
	abs_path = get_abs_path(cmd->value[0], paths, ms);
	if (!abs_path)
		exit(127);
	child_signal();
	//debug
//	/*
	fprintf(stderr, "[CHILD] value[0]=%s\n",cmd->value ? cmd->value[0] : "NULL");
	for (int i = 0; cmd->assigns && cmd->assigns[i]; i++)
    	fprintf(stderr, "[CHILD] assigns[%d]=%s\n", i, cmd->assigns[i]);
	if (!cmd->assigns || !cmd->assigns[0])
    	fprintf(stderr, "[CHILD] assigns empty/NULL\n"); 
	fprintf(stderr, "[EXEC CHILD] cmd=%s builtin=%d\n", cmd->value ? cmd->value[0] : "NULL", is_builtin(cmd));
//	*/
	//end
	execve(abs_path, cmd->value, handle_assigns(ms, cmd));
	exit(126);
}


int	exec_fork(t_exec_cmd *cmd, t_minishell *ms)
{
	pid_t	pid;
	int		status;

	if (!cmd->value || !cmd->value[0])
		return (handle_assigns(ms, cmd), 0);
	if (is_builtin(cmd) == true)
		return (exec_builtin_parent(cmd, ms));
	parent_signal();
	pid = fork();
	if (pid == -1)
		redir_error("fork");
	if (pid == 0)
	{
		ms->in_child = true;
		child_signal();
		exec_in_child(cmd, ms);
	}
	waitpid(pid, &status, 0);
	interactive_signal();
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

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

	if (!cmd || !*cmd)
		return (NULL);
	if (access(cmd, X_OK) == 0)
		return (gc_strdup(cmd, ms));
	if (!paths)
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
