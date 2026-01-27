/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:42:01 by jkis              #+#    #+#             */
/*   Updated: 2026/01/12 14:42:03 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

typedef enum e_token_type {
	WORD;
	PIPE;
	IN_REDIR;
	OUT_REDIR;
	HERE_DOC;
	APPEND;
	END;
	AND_IF;
	OR_IF;
	L_PAREN;
	R_PAREN;
	ASSIGNMENT_WORD;
}	t_token_type;

typedef struct s_token {
	t_token_type	type;
	char			*value;
	t_token			*next;
}	t_token;

typedef enum e_quote_state {
	NO_QUOTE;
	SINGLE_QUOTE;
	DOUBLE_QUOTE;
} t_quote_state;

typedef struct s_lexer {
	t_quote_state	quote_state;
	char			*input;
	char			*position;
	t_token			*tokens;
	t_token			*last;
} t_lexer;

#endif