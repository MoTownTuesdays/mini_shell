/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:37:08 by jkis              #+#    #+#             */
/*   Updated: 2026/01/12 14:41:39 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* need one function that sets the enum types, 
need another one to properly iterate through the line, skipping spaces
and keeping correct track of the words and the quotes 
functions for properly freeing in case of error (e.g.: unclosed quote
means immediate exit - what exit code (2?)?)*/

#include "lexer.h"
