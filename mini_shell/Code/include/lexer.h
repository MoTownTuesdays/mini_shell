/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:42:01 by jkis              #+#    #+#             */
/*   Updated: 2026/05/05 16:57:45 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "minishell.h"

// Tokens for the lexer
typedef enum e_token_type
{
	WORD,
	ASSIGNMENT_WORD,
	IN_REDIR,
	OUT_REDIR,
	PIPE,
	HERE_DOC,
	APPEND,
	AND_IF,
	OR_IF,
	L_PAREN,
	R_PAREN,
	END = -1,
}	t_token_type;

// Quote types for the lexer
typedef enum e_quote_type
{
	NONE,
	SINGLE,
	DOUBLE,
	MIXED,
}	t_quote_type;

// Lexing token struct
typedef struct s_token
{
	t_token_type	type;
	t_quote_type	quote_type;
	char			*value;
	struct s_token	*next;
}	t_token;

// Operators defined for lexing
typedef struct s_operator
{
	char			*str;
	t_token_type	type;
}	t_operator;

// Main lexer struct
typedef struct s_lexer
{
	t_quote_type	token_quote_type;
	char			*input;
	char			*position;
	int				unquoted_part;
	t_token			*tokens;
	t_token			*last;
	t_minishell		*ms;
}	t_lexer;

t_token	*lexer(t_lexer *lexer, t_minishell *ms);
void			init_lexer(t_lexer *lexer, t_minishell *ms);
void			lexer_error(t_lexer *lexer, char *error_msg);
void			*add_token(t_lexer *lexer, t_token_type type,
					char *value, t_quote_type quote_type);
char			*handle_word(t_lexer *lexer);
char			*handle_word_parts(t_lexer *lexer);
char			*handle_single_quoted_word(t_lexer *lexer);
char			*handle_double_quoted_word(t_lexer *lexer);
char			*handle_assignment(t_lexer *lexer, char *word);
char			*handle_operator(t_lexer *lexer);
int				ft_isspace(char c);
int				ft_isoperator(char c);
int				ft_isquote(char c);
int				ft_is_valid_assignment(char *str);
t_operator		*get_operator_table(void);
t_operator		which_operator(t_lexer *lexer);
void			get_input_line(t_minishell *ms);

//tester functions

const char		*token_type_to_str(t_token_type type);
const char		*quote_type_to_str(t_quote_type quote_type);
//static void	print_token(t_token *token);
int				main(void);

#endif
