/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 18:47:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/17 18:13:53 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H

# include "minishell.h"

# ifndef PARSING_MATRIX
#  define PARSING_MATRIX		{0} // change this to 0 when compiling
#  define PARSING_DEF			false
# else
#  define PARSING_DEF			true
# endif

# define PM_COLS				5
# define PM_ROWS				192



// ABOVE shoud be set to 2
// but it will be tricky cuz of the parsing_matrix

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


#endif
