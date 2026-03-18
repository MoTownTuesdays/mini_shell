

#include "minishell.h"

t_semval	reduce_cmd_prefix(t_semval *rhs, int pop_count)
{
	t_cmd_build	cmd;

	cmd.assign = NULL;
	cmd.cmd_argv = NULL;
	cmd.redirs = NULL;
	if(pop_count == 1)
	{
		if(rhs[0].symbol == PM_IO_REDIRECT)
			cmd.redirs = rhs[0].redir;
		else if(rhs[0].symbol == PM_ASSIGNMENT_WORD)
			cmd.assign = ft_arradd(NULL, rhs[0].word);
		return(sem_cmd_build(PM_CMD_PREFIX, cmd));
	}
	if(pop_count == 2)
	{
		if(rhs[1].symbol == PM_IO_REDIRECT)
			redir_add_back(&cmd.redirs, rhs[1].redir);
		if(rhs[1].symbol == PM_ASSIGNMENT_WORD)
			cmd.assign = ft_arradd(cmd.assign, rhs[1].word);
		return(sem_cmd_build(PM_CMD_PREFIX, cmd));
	}
	return(sem_none());
}

t_semval	reduce_cmd_suffix(t_semval *rhs, int pop_count)
{
	t_cmd_build	cmd;

	cmd.assign = NULL;
	cmd.redirs = NULL;
	cmd.cmd_argv = NULL;
	if(pop_count == 1)
	{
		if(rhs[0].symbol == PM_IO_REDIRECT)
			cmd.redirs = rhs[0].redir;
		if(rhs[0].symbol == PM_WORD)
			cmd.cmd_argv = ft_arradd(NULL, rhs[0].word);
		return(sem_cmd_build(PM_CMD_SUFFIX, cmd));
	}
	if(pop_count == 2)
	{
		if(rhs[1].symbol == PM_IO_REDIRECT)
			redir_add_back(&cmd.redirs, rhs[1].redir);
		if(rhs[1].symbol == PM_WORD)
			cmd.cmd_argv = ft_arradd(cmd.cmd_argv, rhs[1].word);
		return(sem_cmd_build(PM_CMD_SUFFIX, cmd));
	}
	return(sem_none());
}
