/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:59:50 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/06 14:25:23 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_cleanup(t_minishell *ms)
{
	gc_exit(ms, "minishell exited");
	clear_env(ms);
	exit(ms->last_exit_status); //probably move this outside of here
}

void	clear_env(t_minishell *ms)
{
	ft_lstclear(&ms->env_list, free_env_node); // Mo: this needs to be ft_lstclear for t_env **
	ft_lstclear(&ms->var_assigns, free_var_node); // Mo: this neeeds to be for t_var **
	free_array(ms->env_array);
}

void	free_env_node(void *node)
{
	t_env	*env;

	env = (t_env *)node;
	free(env->key);
	free(env->value);
	free(env);
}

void	free_var_node(void *node)
{
	t_var	*var;

	var = (t_var *)node;
	free(var->name);
	free(var->value);
	free(var);
}

void	free_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
