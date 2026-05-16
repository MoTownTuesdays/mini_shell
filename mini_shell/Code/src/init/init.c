/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:20:40 by jkis              #+#    #+#             */
/*   Updated: 2026/05/11 17:05:31 by kisjulia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_shlvl(t_minishell *ms, int *found)
{
	t_env	*node;

	node = ms->env_list;
	while (node)
	{
		if (!ft_strcmp(node->key, "SHLVL"))
		{
			*found = 1;
			return (ft_atoi(node->value));
		}
		node = node->next;
	}
	*found = 0;
	return (0);
}

int	ft_shlvl(t_minishell *ms)
{
	int		shlvl;
	int		found;
	char	*addable_shlvl;

	shlvl = get_shlvl(ms, &found);
	if (!found)
		return (add_env_var(ms, "SHLVL", "1", 1));
	if (shlvl < 0)
		return (update_env_var(ms, "SHLVL", "0"));
	addable_shlvl = ft_itoa(shlvl + 1);
	if (!addable_shlvl)
		return (1);
	if (found == 0)
		add_env_var(ms, "SHLVL", "1", 1);
	if (update_env_var(ms, "SHLVL", addable_shlvl))
	{
		free(addable_shlvl);
		return (1);
	}
	free(addable_shlvl);
	return (0);
}

void	init_ms(t_minishell *ms, char **envp)
{
	ft_bzero(ms, sizeof(t_minishell));
	ms->env_list = copy_env(ms, envp);
	ft_shlvl(ms);
	ms->env_array = env_to_array(ms);
	ms->garbage = NULL;
	interactive_signal(false);
}

void	get_input(t_minishell *ms)
{
	free(ms->input);
	if (!isatty(STDIN_FILENO))
	{
		ms->input = get_next_line(STDIN_FILENO);
		if (!ms->input)
		{
			ms_cleanup(ms);
			exit(ms->last_exit_status);
		}
		return ;
	}
	interactive_signal(true);
	ms->input = readline("minishell$ ");
	interactive_signal(false);
	if (!ms->input)
	{
		ft_putstr_fd("exit\n", 1);
		ms_cleanup(ms);
		exit(ms->last_exit_status);
	}
	else if (*ms->input)
		add_history(ms->input);
}
