/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/13 16:28:33 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
		main_loop(&ms);
	}
}

void	main_loop(t_minishell *ms)
{
	t_lexer		lex;
	t_token		*lexed_input;
	t_ast		*parsed_ast;
	t_exec_ast	*exec_ast;
	int			heredoc_status;

	lexed_input = lexer(&lex, ms);
	if (!lexed_input)
		return (exit_main_loop(ms, 2));
	parsed_ast = parser(lexed_input, ms);
	if (!parsed_ast)
		return (exit_main_loop(ms, 2));
	exec_ast = ms_expand(parsed_ast, ms);
	if (!exec_ast)
		return (exit_main_loop(ms, 2));
	heredoc_status = handle_heredocs(exec_ast, ms);
	if (heredoc_status != 0)
		return (exit_main_loop(ms, heredoc_status));
	ms->last_exit_status = execution(exec_ast, ms);
	gc_cleanup(ms);
}

void	exit_main_loop(t_minishell *ms, int status)
{
	ms->last_exit_status = status;
	gc_cleanup(ms);
}
