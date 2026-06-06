/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:42:01 by jkis              #+#    #+#             */
/*   Updated: 2026/06/06 17:17:17 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "defines.h"

t_token			*lexer(t_lexer *lexer, t_minishell *ms);
void			init_lexer(t_lexer *lexer, t_minishell *ms);
void			*add_token(t_lexer *lexer, t_token_type type,
					char *value, t_quote_type quote_type);
char			*handle_word(t_lexer *lexer);
char			*handle_word_parts(t_lexer *lexer);
char			*handle_single_quoted_word(t_lexer *lexer);
char			*handle_double_quoted_word(t_lexer *lexer);
char			*handle_assignment(t_lexer *lexer, char *word);
int				is_command_start_token(t_token_type type);
char			*handle_operator(t_lexer *lexer);
int				ft_isspace(char c);
int				ft_isoperator(char c);
int				is_valid_assignment(char *str);
t_operator		*get_operator_table(void);
t_operator		which_operator(t_lexer *lexer);

#endif
