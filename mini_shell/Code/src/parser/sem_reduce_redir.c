/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_reduce_redir.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 18:45:30 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/17 12:44:05 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	reduce_io_file(t_semval *rhs, int pop_count)
{
	t_redir_kind	kind;
	t_ast_redir		*redir;

	(void)pop_count;
	if(rhs[0].symbol == PM_RED_IN)
		kind = R_IN;
	else if (rhs[0].symbol == PM_RED_OUT)
		kind = R_OUT;
	else if (rhs[0].symbol == PM_APPEND)
		kind = R_APPEND;
	redir = ast_new_redir(kind, rhs[1].word);
	if(!redir)
		return(sem_none());
	return(sem_redir(PM_IO_FILE, redir));
}
t_semval	reduce_io_here(t_semval *rhs, int pop_count)
{
	t_ast_redir		*redir;
	t_redir_kind	kind;

	(void)pop_count;
	if (rhs[0].symbol == PM_HERE_DOC)
		kind = R_HEREDOC;
	redir = ast_new_redir(kind, rhs[1].word); // the rhs[0] value would be the operator which has no semval
	if(!redir)
		return(sem_none());
	return(sem_redir(PM_HERE_DOC, redir));
}
t_semval	reduce_io_redirect(t_semval *rhs, int pop_count)
{
	(void)pop_count;
	return(sem_redir(PM_IO_REDIRECT, rhs[0].redir));
}
t_semval	reduce_redirect_list(t_semval *rhs, int pop_count)
{
	if(pop_count == 1)
		return(sem_redir(PM_REDIRECT_LIST, rhs[0].redir));
	if(pop_count == 2)
	{
		redir_add_back(&rhs[0].redir, rhs[1].redir);
		return(sem_redir(PM_REDIRECT_LIST, rhs[0].redir));
	}
	return(sem_none());
}
