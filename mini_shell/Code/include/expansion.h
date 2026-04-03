/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 13:36:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/02 18:43:37 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "minishell.h"

void	free_str_arr(char **arr);
void	free_exec_redirs(t_exec_redir *redirs);
void	free_exec_cmd(t_exec_cmd *cmd);



#endif
