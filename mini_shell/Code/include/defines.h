/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 18:47:22 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/11 17:01:57 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H


# ifndef PARSING_MATRIX
#  define PARSING_MATRIX		0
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

#endif
