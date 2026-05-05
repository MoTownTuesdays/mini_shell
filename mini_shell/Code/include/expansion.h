/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/05 16:56:38 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"

// Expansion segments for mixed quote type
typedef enum e_segment_type
{
	SEG_SINGLE,
	SEG_DOUBLE,
	SEG_UNQUOTED,
}	t_segment_type;

t_exec_ast		*ms_expand(t_ast *parsed_input, t_minishell *ms);
t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *ms);
t_exec_cmd		*expand_cmd(t_cmd *ast_cmd, t_minishell *ms);

t_exec_redir	*new_expanded_redir(t_ast_redir *ast_redir, t_minishell *ms);
char			*expand_word_to_str(t_word *word, t_minishell *ms);
char			*expand_delimiter_to_str(t_word *word, t_minishell *ms);

char			*remove_quote(char *src, int quote_type, t_minishell *ms);
char			*remove_quotes_both(char *src, t_minishell *ms);

void			get_env_val(char **str_expanded,char *name, t_minishell *ms);
char			*expand_question_mark(char *result, t_minishell *ms);
void			set_assign(char **str_expanded, char *src, t_minishell *ms);
char			*append_str_gc(char *dst, char *src, t_minishell *ms);
char			*append_char_gc(char *dst, char c, t_minishell *ms);

char			**expand_word_arr(t_word **words, t_minishell *ms);
char			**expand_one_word_to_arr(t_word *word, t_minishell *ms);

void			free_str_arr(char **arr);

char			**expand_unquoted_to_arr(char *src, t_minishell *ms);
char			*expand_single_quote(char *src, t_minishell *ms);
char			*expand_double_quote(char *src, t_minishell *ms);
char			*expand_mixed_quotes(char *src, t_minishell *ms);
char			*expand_dollar(char *src, t_minishell *ms);


#endif
