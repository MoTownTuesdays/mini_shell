/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/05 16:25:43 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"
#include "expansion.h"
#include "lexer.h"

int	main(int ac, char **av, char **envp)
{
	t_minishell	ms;

	(void)ac;
	(void)av;
	init_ms(&ms, envp);
	if (PARSING_DEF == false)
		ms_cleanup(&ms);
	while (1)
	{
		get_input(&ms);
		main_loop(&ms);
	}
}

void	main_loop(t_minishell *ms)
{
	t_lexer		lex;
	t_token		*tokens;
	t_ast		*ast;
	t_exec_ast	*exec_ast;
	int			exec_status;

	exec_status = 0;
	tokens = lexer(&lex, &ms);
	ast = parser(&tokens, ms);
	exec_ast = ms_expand(&ast, ms);
	exec_status = execution(exec_ast, ms);
}
