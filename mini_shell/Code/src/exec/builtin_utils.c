/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 11:42:07 by jkis              #+#    #+#             */
/*   Updated: 2026/05/08 17:04:53 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_builtin(t_exec_cmd *cmd)
{
	char	*name;

	//add these two lines for debug
	if (!cmd->value || !cmd->value[0])
		return (false);
	//end
	name = cmd->value[0];
	if (!ft_strcmp(name, "echo") || !ft_strcmp(name, "cd"))
		return (true);
	if (!ft_strcmp(name, "pwd") || !ft_strcmp(name, "export"))
		return (true);
	if (!ft_strcmp(name, "unset") || !ft_strcmp(name, "env"))
		return (true);
	if (!ft_strcmp(name, "exit"))
		return (true);
	return (false);
}

int	run_builtin(t_exec_cmd *cmd, t_minishell *ms)
{
	char	*name;

	name = cmd->value[0];
	if (!ft_strcmp(name, "echo"))
		return (ft_echo(ms, cmd->value));
	if (!ft_strcmp(name, "cd"))
		return (ft_cd(ms, cmd->value));
	if (!ft_strcmp(name, "pwd"))
		return (ft_pwd(ms));
	if (!ft_strcmp(name, "export"))
		return (ft_export(ms, cmd->value));
	if (!ft_strcmp(name, "unset"))
		return (ft_unset(ms, cmd->value));
	if (!ft_strcmp(name, "env"))
		return (ft_env(ms));
	if (!ft_strcmp(name, "exit"))
		return (ft_exit(ms, cmd->value));
	return (1);
}

//following function only added for debugging
int  run_builtin_with_assigns(t_exec_cmd *cmd, t_minishell *ms)
{
    char    **split;
    int     i;
    int     status;

   // fprintf(stderr, "[RBA] builtin='%s', stdout F_GETFL=%d, isatty=%d\n",
   //     cmd->value[0], fcntl(1, F_GETFL), isatty(1));
    i = 0;
    while (cmd->assigns && cmd->assigns[i])
    {
        split = gc_split(cmd->assigns[i], '=', ms);
        add_env_var(ms, split[0], split[1], 1);
        i++;
    }
    status = run_builtin(cmd, ms);
    //fflush(stdout);
    //fprintf(stderr, "[RBA] builtin done, status=%d\n", status);
    i = 0;
    while (cmd->assigns && cmd->assigns[i])
    {
        split = gc_split(cmd->assigns[i], '=', ms);
        ft_unset(ms, (char *[]){NULL, split[0], NULL});
        i++;
    }
    return (status);
}
//end

int	exec_builtin_parent(t_exec_cmd *cmd, t_minishell *ms)
{
	int	saved_fd_in;
	int	saved_fd_out;
	int	status;

	saved_fd_in = dup(STDIN_FILENO);
	saved_fd_out = dup(STDOUT_FILENO);
	//debug fix try
	//char **saved_env = ms->env_array;                    // save
   // ms->env_array = handle_assigns(ms, cmd);      // swap in
	//end
	if (handle_redirs(cmd->redirs) == 1)
		return (1);
	//status = run_builtin(cmd, ms);     only for debug!!
	status = run_builtin_with_assigns(cmd, ms);
	//end
	dup2(saved_fd_in, STDIN_FILENO);
	dup2(saved_fd_out, STDOUT_FILENO);
	close(saved_fd_in);
	close(saved_fd_out);
	//debug try to fix
	//ms->env_array = saved_env;                    // restore
	//end
	return (status);
}
