/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:56:22 by kisjulia          #+#    #+#             */
/*   Updated: 2026/04/29 12:07:03 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int main(int ac, char ** av, char **envp)
{
    setup_signals();
    while (command)
    {
        lexer();
        parser();
        expand();
        execute();
        gc_exit();   
    }
    ms_cleanup();
}