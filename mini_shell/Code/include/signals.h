/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 15:10:01 by kisjulia          #+#    #+#             */
/*   Updated: 2026/04/28 15:11:47 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include "minishell.h"

void	sigint_handler(int sig);
void	child_signal(void);
void	parent_signal(void);
void	interactive_signal(void);

#endif