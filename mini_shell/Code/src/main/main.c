/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/16 19:15:50 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exit_main_loop(t_minishell *ms, int status);

int	main(int ac, char **av, char **envp)
{
	t_minishell	ms;

	(void)ac;
	(void)av;
	init_ms(&ms, envp);
	if (PARSING_DEF == false)
	{
		ms_cleanup(&ms);
		exit(ms.last_exit_status);
	}
	while (1)
	{
		get_input(&ms);
		if (g_signal == SIGINT)
		{
			ms.last_exit_status = 130;
			g_signal = 0;
		}
		main_loop(&ms);
	}
}

void	main_loop(t_minishell *ms)
{
	t_lexer	lex;
	t_token	*lexed_input;
	t_ast	*parsed_ast;

	lexed_input = lexer(&lex, ms);
	if (!lexed_input)
		return (exit_main_loop(ms, 2));
	parsed_ast = parser(lexed_input, ms);
	if (!parsed_ast)
		return (exit_main_loop(ms, 2));
	ms->last_exit_status = execution(parsed_ast, ms);
	gc_cleanup(ms);
}

static void	exit_main_loop(t_minishell *ms, int status)
{
	ms->last_exit_status = status;
	gc_cleanup(ms);
}
