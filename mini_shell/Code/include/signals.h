/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 15:10:01 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/16 19:22:12 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include "minishell.h"

void	sigint_handler(int sig);
void	sigint_handler_readline(int sig);
void	child_signal(void);
void	parent_signal(void);
void	interactive_signal(bool in_readline);
void	sigint_heredoc(int sig);
void	heredoc_signal(void);

#endif