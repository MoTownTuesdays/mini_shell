/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:59:50 by kisjulia          #+#    #+#             */
/*   Updated: 2026/04/29 12:03:53 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void    ms_cleanup(t_minishell *ms)
{
    gc_exit(ms);
    //free env list, array, local variable list
    //what else?
    exit(ms->last_exit_status);
}