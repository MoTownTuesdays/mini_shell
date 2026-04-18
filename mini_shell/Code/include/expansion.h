/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 17:54:41 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"



t_exec_redir	*expand_redirs(t_ast_redir *ast_redirs, t_minishell *sh);
t_exec_cmd		*expand_cmd(t_cmd *ast_cmd, t_minishell *sh);

t_exec_redir	*new_expanded_redir(t_ast_redir *ast_redir, t_minishell *sh);

char			*get_env_val(char *name, t_minishell *sh);
char			*remove_quote(char *src, int quote_type, t_minishell *sh);
void			set_assign(char *expanded, char *src, t_minishell *sh);

void			free_str_arr(char **arr);
void			free_exec_redirs(t_exec_redir *redirs);
void			free_exec_cmd(t_exec_cmd *cmd);


char			**expand_unquoted_to_arr(char *src, t_minishell *sh);
char			*expand_single_quote(char *src, t_minishell *sh);
char			*expand_double_quotes(char *src, t_minishell *sh);
char			*expand_mixed_quotes(char *src, t_minishell *sh);
char			*expand_dollar(char *src, t_minishell *sh);


#endif
