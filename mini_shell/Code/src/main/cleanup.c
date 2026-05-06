/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:59:50 by kisjulia          #+#    #+#             */
/*   Updated: 2026/05/06 16:32:01 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_cleanup(t_minishell *ms)
{
	rl_clear_history();
	gc_exit(ms, "minishell exited");
	clear_env(ms);
	exit(ms->last_exit_status); //probably move this outside of here
}

void	clear_env(t_minishell *ms)
{
	free_env_list(&ms->env_list);
	free_var_list(&ms->var_assigns);
	free_array(ms->env_array);
}

void	free_env_list(t_env **env)
{
	t_env	*current;
	t_env	*next;
	
	current = *env;
	while (current)
	{
		next = current->next;
		free(current->key);
		free(current->value);
		free(current);
		current = next;
	}
	*env = NULL;
}

void	free_var_list(t_var **var)
{
	t_var	*current;
	t_var	*next;

	current = *var;
	while (var)
	{
		next = current->next;
		free(current->name);
		free(current->value);
		free(current);
		current = next;
	}
	*var = NULL;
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
