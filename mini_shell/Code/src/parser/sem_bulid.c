/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_bulid.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 16:50:55 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/12 15:46:59 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	sem_none(void)
{
	t_semval	out;

	out.symbol = PM_NOTHING;
	out.type = SEM_NONE;
	out.ast = NULL;
	// Because the payload is a union,
	// writing to one member initializes the whole union storage.
	return(out);
}

t_semval	sem_word(int symbol, char *word)
{
	t_semval	out;

	out.symbol = symbol;
	out.type = SEM_WORD;
	out.word = word;
	return(out);
}
t_semval	sem_redir(int symbol, t_ast_redir *redir)
{
	t_semval	out;

	out.symbol = symbol;
	out.type = SEM_REDIR;
	out.redir = redir;
	return(out);
}
t_semval	sem_cmd_build(int symbol, t_cmd_build cmd_build)
{
	t_semval	out;

	out.symbol = symbol;
	out.type = SEM_CMD_BUILD;
	out.cmd_build = cmd_build;
	return(out);
}
t_semval	sem_ast(int symbol, t_ast *ast)
{
	t_semval	out;

	out.symbol = symbol;
	out.type = SEM_AST;
	out.ast = ast;
	return(out);
}
