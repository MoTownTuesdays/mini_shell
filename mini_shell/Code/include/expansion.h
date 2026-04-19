/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/19 21:00:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"

typedef enum e_segment_type
{
	SEG_SINGLE,
	SEG_DOUBLE,
	SEG_UNQUOTED,
}	t_segment_type;

t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *sh);
t_exec_cmd		*expand_cmd(t_cmd *ast_cmd, t_minishell *sh);

t_exec_redir	*new_expanded_redir(t_ast_redir *ast_redir, t_minishell *sh);
char			*expand_word_to_str(t_word *word, t_minishell *sh);
char			*expand_delimiter_to_str(t_word *word, t_minishell *sh);



char			*remove_quote(char *src, int quote_type, t_minishell *sh);
char			*remove_quotes_both(char *src, t_minishell *sh);


void			get_env_val(char **str_expanded,char *name, t_minishell *sh);
char			*expand_question_mark(char *result, t_minishell *sh);
void			set_assign(char **str_expanded, char *src, t_minishell *sh);
char			*append_str_gc(char *dst, char *src, t_minishell *sh);
char			*append_char_gc(char *dst, char c, t_minishell *sh);

char			**expand_word_arr(t_word **words, t_minishell *sh);
char			**expand_one_word_to_arr(t_word *word, t_minishell *sh);

void			free_str_arr(char **arr);

char			**expand_unquoted_to_arr(char *src, t_minishell *sh);
char			*expand_single_quote(char *src, t_minishell *sh);
char			*expand_double_quote(char *src, t_minishell *sh);
char			*expand_mixed_quotes(char *src, t_minishell *sh);
char			*expand_dollar(char *src, t_minishell *sh);


#endif
