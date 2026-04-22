/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 17:58:50 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/22 15:39:18 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_semval	sem_none(void)
{
	t_semval	out;

	out.symbol = PM_NOTHING;
	out.quote_type = NONE;
	out.type = SEM_NONE;
	out.ast = NULL;
	// Because the payload is a union,
	// writing to one member initializes the whole union storage.
	return (out);
}

t_semval	sem_word(t_pm_elm symbol, char *word, t_quote_type quote_type)
{
	t_semval	out;

	out.symbol = symbol;
	out.quote_type = quote_type;
	out.type = SEM_WORD;
	out.word = word;
	return (out);
}

t_semval	sem_redir(t_pm_elm symbol, t_ast_redir *redir)
{
	t_semval	out;

	out.symbol = symbol;
	out.quote_type = NONE;
	out.type = SEM_REDIR;
	out.redir = redir;
	return (out);
}

t_semval	sem_cmd_build(t_pm_elm symbol, t_cmd_build cmd_build)
{
	t_semval	out;

	out.symbol = symbol;
	out.quote_type = NONE;
	out.type = SEM_CMD_BUILD;
	out.cmd_build = cmd_build;
	return (out);
}

t_semval	sem_ast(t_pm_elm symbol, t_ast *ast)
{
	t_semval	out;

	out.symbol = symbol;
	out.quote_type = NONE;
	out.type = SEM_AST;
	out.ast = ast;
	return (out);
}
