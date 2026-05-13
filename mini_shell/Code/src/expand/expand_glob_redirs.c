/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_glob_redirs.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:46:14 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/13 15:47:50 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	glob_redirs_error(char *target, t_minishell *ms);

char	*expand_glob_redir(char *target, t_minishell *ms)
{
	char	**matches;
	int		len;

	if (!target)
		return (NULL);
	if (!has_glob(target))
		return (target);
	matches = glob_expand_token(target, ms);
	if (!matches)
		return (target);
	len = ft_arrlen(matches);
	if (len == 1)
		return (matches[0]);
	glob_redirs_error(target, ms);
	return (NULL);
}

static void	glob_redirs_error(char *target, t_minishell *ms)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(target, STDERR_FILENO);
	ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
	ms->last_exit_status = 1;
}
