/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 15:47:46 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/07 16:49:01 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "defines.h"

/*
	parser functions
*/

int		ft_input_size(t_token *input);
int		get_action_row(const int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);
int		get_exact_row(const int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state);
void	redir_add_back(t_ast_redir **list, t_ast_redir *new);
t_stack	*init_stack(unsigned int capacity, t_minishell *ms);
int		parsing_step(t_stack *prs_stk, t_pm_elm look_tk_symbl, t_minishell *ms);
t_ast	*parser(t_token *input, t_minishell *ms);

/*
	AST functions
*/
t_ast		*create_ast_node (t_ast_type type, t_minishell *ms);
t_ast		*ast_new_cmd (t_cmd	cmd, t_minishell *ms);
t_ast		*ast_new_pipeline(t_ast *left, t_ast *right, t_minishell *ms);
t_ast		*ast_new_subshell(t_ast *child, t_minishell *ms);
t_ast		*ast_new_binary(t_ast_type type, t_ast *left, t_ast *right, t_minishell *ms);
t_ast_redir	*ast_new_redir(t_redir_kind kind, t_word *value, t_minishell *ms);

/*
	semantic value constructors
*/
t_semval	sem_none(void);
t_semval	sem_word(t_pm_elm symbol, char *word, t_quote_type quote_type);
t_semval	sem_redir(t_pm_elm symbol, t_ast_redir *redir);
t_semval	sem_cmd_build(t_pm_elm symbol, t_cmd_build cmd_build);
t_semval	sem_ast(t_pm_elm symbol, t_ast *ast);

/*
	token to semantic value
*/
t_semval	token_to_semval(t_token *input);

/*
	reduction dispatcher
*/
t_semval	reduce_by_symbol(int lhs_symbol, t_semval *rhs, int pop_count,
				t_minishell *ms);

/*
	AST reducers
*/

t_semval	reduce_and_or(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_pipe_sequence(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_command(t_semval *rhs, int pop_count);
t_semval	reduce_subshell(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_simple_command(t_semval *rhs, int pop_count, t_minishell *ms);

/*
	word_like reductions
*/

t_semval	reduce_cmd_name(t_semval *rhs);
t_semval	reduce_cmd_word(t_semval *rhs);
t_semval	reduce_filename(t_semval *rhs);
t_semval	reduce_here_end(t_semval *rhs);

/*
	redirection-related reductions
*/
t_semval	reduce_io_file(t_semval *rhs, t_minishell *ms);
t_semval	reduce_io_here(t_semval *rhs, t_minishell *ms);
t_semval	reduce_io_redirect(t_semval *rhs);
t_semval	reduce_redirect_list(t_semval *rhs, int pop_count);

/*
	command-building reductions
*/
t_semval	reduce_cmd_prefix(t_semval *rhs, int pop_count, t_minishell *ms);
t_semval	reduce_cmd_suffix(t_semval *rhs, int pop_count, t_minishell *ms);

/*
	utilities
*/
int			push_entry(t_stack *prs_st, int new_state, t_semval look_tk,
				t_minishell *ms);
int			top_state(t_stack *prs_stk);
void		set_rhs(t_stack *prs_stk, t_semval *rhs,
				int pop_count);
int			t_word_arr_len(t_word **arr);
t_word		*t_word_new(char *value, t_quote_type quote_type, t_minishell *ms);
t_word		**t_word_arr_add(t_word **arr, t_word *word, t_minishell *ms);
t_word		**t_word_arr_merge(t_word **dst, t_word **src, t_minishell *ms);

//debugg
void	debug_print_action(int row, const int (*mtrx)[PM_COLS]);
void	debug_print_stack(t_stack *stk);

#endif
