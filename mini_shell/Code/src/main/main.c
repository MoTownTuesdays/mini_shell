/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/08 16:56:33 by kisjulia         ###   ########.fr       */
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
		//debug
	//	fprintf(stderr, "INPUT: %s\n", ms.input);
		//end
		main_loop(&ms); // the result gets lost i think
	}
}
/*
void	main_loop(t_minishell *ms)
{
	t_lexer		lex;
	t_token		*lexed_input;
	t_ast		*parsed_ast;
	t_exec_ast	*exec_ast;
	//int			exec_status;

	lexed_input = lexer(&lex, ms);
	parsed_ast = parser(lexed_input, ms);
	exec_ast = ms_expand(parsed_ast, ms);
	//exec_status = 
	execution(exec_ast, ms);
}
*/
void    main_loop(t_minishell *ms)
{
    t_lexer     lex;
    t_token     *lexed_input;
    t_ast       *parsed_ast;
    t_exec_ast  *exec_ast;

    //fprintf(stderr, "[MAIN] starting main_loop, input: '%s'\n", ms->input);

    lexed_input = lexer(&lex, ms);
   // fprintf(stderr, "[MAIN] lexer done, lexed_input=%p\n", (void *)lexed_input);

    parsed_ast = parser(lexed_input, ms);
    //fprintf(stderr, "[MAIN] parser done, parsed_ast=%p\n", (void *)parsed_ast);

    exec_ast = ms_expand(parsed_ast, ms);
	//debug
    /*fprintf(stderr, "[MAIN] expand done, exec_ast=%p\n", (void *)exec_ast);
	fprintf(stderr, "[AST] type=%d\n", exec_ast ? exec_ast->type : -1);
	if (exec_ast && exec_ast->type == EXEC_CMD && exec_ast->cmd)	
	{
    	fprintf(stderr, "[AST] value[0]=%s\n",
        	exec_ast->cmd->value && exec_ast->cmd->value[0]
        	? exec_ast->cmd->value[0] : "NULL");
    	for (int i = 0; exec_ast->cmd->assigns && exec_ast->cmd->assigns[i]; i++)
        	fprintf(stderr, "[AST] assigns[%d]=%s\n", i, exec_ast->cmd->assigns[i]);
   	 	if (!exec_ast->cmd->assigns || !exec_ast->cmd->assigns[0])
      	 	 fprintf(stderr, "[AST] assigns is empty/NULL\n");
	} */
	//end

    execution(exec_ast, ms);
    //fprintf(stderr, "[MAIN] execution done\n");
}