/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/06 14:31:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	main_loop(t_minishell *ms);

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
		get_input(&ms); // the result gets lost i think
		main_loop(&ms); // the result gets lost i think
	}
}

void	main_loop(t_minishell *ms)
{
	t_lexer		lex;
	t_token		*lexed_input;
	t_ast		*parsed_ast;
	t_exec_ast	*exec_ast;
	int			exec_status;

	lexed_input = lexer(&lex, ms);
	parsed_ast = parser(lexed_input, ms);
	exec_ast = ms_expand(parsed_ast, ms);
	exec_status = execution(exec_ast, ms);
}
