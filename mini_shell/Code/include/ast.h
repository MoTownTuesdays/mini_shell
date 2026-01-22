/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:26:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/01/13 15:13:45 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_H
# define AST_h

typedef enum e_ast_kind
{
	AST_SIMPLE_CMD,
	AST_GROUP,
	AST_PIPELINE,
	AST_AND,
	AST_OR,
}	t_ast_kind;

typedef enum e_redir_kind
{
	R_IN,
	R_OUT,
	R_APPEND,
	R_HEREDOC,
}	t_redir_kind;


#endif
