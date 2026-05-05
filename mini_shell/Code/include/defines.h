/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 18:47:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/05 17:00:57 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H

# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/resource.h>
# include <unistd.h>
# include <fcntl.h>
# include <dirent.h>
# include <string.h>
# include <stdlib.h>
# include <termios.h>
# include <term.h>
# include <errno.h>
# include <stdarg.h> // not sure we need this anymore
# include <stdbool.h>
# include <limits.h>
# include "minishell.h"


# ifndef PARSING_MATRIX
#  define PARSING_MATRIX		0
#  define PARSING_DEF			false
# else
#  define PARSING_DEF			true
# endif

# define PM_COLS				5
# define PM_ROWS				192

# define SUCCESS				0
# define FAIL					-1

// error returns
# define MALLOC_FAIL			12

# define SPACE					' '
# define BACKSLASH				'_'
# define SINGLE_QUOTE			'\''
# define DOUBLE_QUOTE			'\"'
# define DOLLAR_SIGN			'$'
# define EQUAL_SIGN				'='
# define QUESTION_MARK			'?'
# define EMPTY_STR				""

# define PARSER_SYNTAX_ERROR_MSG	"minishell: parse error near `%s'\n"
# define LEXER_SYNTAX_ERROR_MSG		"minishell: syntax error: unclosed quote"


#endif
