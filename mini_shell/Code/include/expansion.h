/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/12 22:06:02 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "defines.h"

t_exec_ast		*ms_expand(t_ast *parsed_input, t_minishell *ms);
t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *ms);
t_exec_cmd		*expand_cmd(t_cmd *ast_cmd, t_minishell *ms);

char			*remove_quote(char *src, int quote_type, t_minishell *ms);
char			*remove_quotes_both(char *src, t_minishell *ms);
int				find_quote_end(char *src, int start, char quote);
int				find_unquoted_end(char *src, int start);


void			get_env_val(char **str_expanded,char *name, t_minishell *ms);
char			*expand_question_mark(char *result, t_minishell *ms);
void			set_assign(char **str_expanded, char *src, t_minishell *ms);
char			*append_str_gc(char *dst, char *src, t_minishell *ms);
char			*append_char_gc(char *dst, char c, t_minishell *ms);

char			**expand_word_arr(t_word **words, t_minishell *ms);

char			**expand_unquoted_to_arr(char *src, t_minishell *ms);
char			*expand_single_quote(char *src, t_minishell *ms);
char			*expand_double_quote(char *src, t_minishell *ms);
char			**expand_mixed_quotes(char *src, t_minishell *ms);
char			*expand_mixed_quotes_to_str(char *src, t_minishell *ms);
char			*expand_parameter(char *src, t_minishell *ms);

void	debug_arr(char *name, char **arr);


#endif
