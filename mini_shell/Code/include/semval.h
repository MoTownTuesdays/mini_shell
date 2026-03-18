/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   semval.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 14:23:01 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/16 11:56:55 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SEMVAL_H
# define SEMVAL_H

# include "ast.h"

typedef enum e_sem_type
{
	SEM_NONE,
	SEM_AST,
	SEM_WORD,
	SEM_REDIR,
	SEM_CMD_BUILD,
}	t_sem_type;

typedef struct s_cmd_build
{
	char		**cmd_argv;
	char		**assign;
	t_ast_redir	*redirs;
}	t_cmd_build;

typedef struct s_semval
{
	int			symbol;
	t_sem_type	type;
	union
	{
		t_ast		*ast;
		char		*word;
		t_ast_redir	*redir;
		t_cmd_build	cmd_build;
	};
}	t_semval;

/*
	semantic value constructors
*/
t_semval	sem_none(void);
t_semval	sem_word(int symbol, char *word);
t_semval	sem_redir(int symbol, t_ast_redir *redir);
t_semval	sem_cmd_build(int symbol, t_cmd_build cmd_build);
t_semval	sem_ast(int symbol, t_ast *ast);

/*
	token to semantic value
*/
t_semval	token_to_semval(t_token *input);

/*
	reduction dispatcher
*/
t_semval	reduce_by_symbol(int lhs_symbol, t_semval *rhs, int pop_count);

/*
	AST reducers
*/

t_semval	reduce_and_or(t_semval *rhs, int pop_count);
t_semval	reduce_pipe_sequence(t_semval *rhs, int pop_count);
t_semval	reduce_command(t_semval *rhs, int pop_count);
t_semval	reduce_subshell(t_semval *rhs, int pop_count);
t_semval	reduce_simple_command(t_semval *rhs, int pop_count);

/*
	word_like reductions
*/

t_semval	reduce_cmd_name(t_semval *rhs, int pop_count);
t_semval	reduce_cmd_word(t_semval *rhs, int pop_count);
t_semval	reduce_filename(t_semval *rhs, int pop_count);
t_semval	reduce_here_end(t_semval *rhs, int pop_count);

/*
	redirection-related reductions
*/
t_semval	reduce_io_file(t_semval *rhs, int pop_count);
t_semval	reduce_io_here(t_semval *rhs, int pop_count);
t_semval	reduce_io_redirect(t_semval *rhs, int pop_count);
t_semval	reduce_redirect_list(t_semval *rhs, int pop_count);

/*
	command-building reductions
*/
t_semval	reduce_cmd_prefix(t_semval *rhs, int pop_count);
t_semval	reduce_cmd_suffix(t_semval *rhs, int pop_count);

/*
	semantic value utils
*/

int			push_entry(t_stack *prs_st, int new_state, t_semval value);
int			top_state(t_stack *prs_stk);
void		pop_right_hand_side(t_stack *prs_stk, t_semval *rhs, int count);


#endif
