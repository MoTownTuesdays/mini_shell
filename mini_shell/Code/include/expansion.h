/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 16:44:27 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "defines.h"

// main expansion dispatcher
t_exec_ast		*ms_expand(t_ast *parsed_input, t_minishell *ms);
// main fucntion for expanding redirections
t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *ms);
// main fucntion for expanding commands
t_exec_cmd		*expand_cmd(t_cmd *ast_cmd, t_minishell *ms);
// helper for mixed qoutes expansion
int				find_quote_end(char *src, int start, char quote);
// helper for mixed qoutes expansion
int				find_unquoted_end(char *src, int start);
//checks name against the list of env values and adds it to 
//str_expanded if found
void			get_env_val(char **str_expanded, char *name, t_minishell *ms);
//checks src against the list of assigns values and adds it to 
//str_expanded if found
void			set_assign(char **str_expanded, char *src, t_minishell *ms);
char			*expand_question_mark(char *result, t_minishell *ms);
//expands t_word to array char **
char			**expand_word_arr(t_word **words, t_minishell *ms);
//used for expanding command argv
char			**expand_unquoted_to_arr(char *src, t_minishell *ms);
char			*expand_single_quote(char *src, t_minishell *ms);
char			*expand_double_quote(char *src, t_minishell *ms);
char			**expand_mixed_quotes(char *src, t_minishell *ms);
//used for expanding redirections
char			*expand_mixed_quotes_to_str(char *src, t_minishell *ms);
//expanding dollar and qouestion mark
char			*expand_parameter(char *src, t_minishell *ms);
char			**expand_glob_arr(char **arr, t_minishell *ms);
char			*expand_glob_redir(char *target, t_minishell *ms);

//utils for glob expansion
char			*restore_glob_mask(char *src, t_minishell *ms);
char			*mask_glob_stars(char *src, t_minishell *ms);
char			**expand_unquoted_no_glob(char *src, t_minishell *ms);
// finds all the filenames and returns them
char			**glob_token(char *pattern, t_minishell *ms);

//utils
char			*append_str_gc(char *dst, char *src, t_minishell *ms);
char			*append_char_gc(char *dst, char c, t_minishell *ms);
char			*remove_quote(char *src, int quote_type, t_minishell *ms);
char			*remove_quotes_both(char *src, t_minishell *ms);
bool			has_glob(char *str);
char			**sort_arr(char **arr);
bool			match_pattern(char *pattern, char *filename);

//debug function
void			debug_arr(char *name, char **arr);

#endif
