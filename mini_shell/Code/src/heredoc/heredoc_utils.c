/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 21:51:36 by jkis              #+#    #+#             */
/*   Updated: 2026/05/17 17:02:54 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_error(char *delim)
{
	ft_putstr_fd("minishell: warning: here-document ", 2);
	ft_putstr_fd("by end-of-file (wanted `", 2);
	ft_putstr_fd(delim, 2);
	ft_putendl_fd("')", 2);
}

int	write_heredoc_line(t_exec_redir *redir, int fd, char *line, t_minishell *ms)
{
	char	*delim_no_quote;
	char	*expanded_line;

	delim_no_quote = remove_quotes_both(redir->delimiter, ms);
	if (!delim_no_quote)
		return (free(line), 0);
	if (ft_strcmp(delim_no_quote, line) == 0)
	{
		free(line);
		return (1);
	}
	if (redir->is_delim_quoted == false)
	{
		expanded_line = expand_parameter(line, ms);
		if (!expanded_line)
			expanded_line = gc_strdup("", ms);
		write(fd, expanded_line, ft_strlen(expanded_line));
	}
	else
		write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
	free(line);
	return (0);
}

int	handle_heredoc_pipeline(t_exec_ast *node, t_minishell *ms)
{
	int	i;
	int	ret;

	i = 0;
	while (i < node->s_pipeline.count)
	{
		ret = handle_heredocs(node->s_pipeline.items[i], ms);
		if (ret != 0)
			return (ret);
		i++;
	}
	return (0);
}
