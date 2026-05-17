/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 17:14:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:16:36 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*remove_quote(char *src, int quote_type, t_minishell *ms)
{
	size_t	i;
	size_t	j;
	char	*dst;

	if (!src)
		return (NULL);
	dst = gc_malloc(ft_strlen(src) + 1, ms);
	i = 0;
	j = 0;
	while (src[i])
	{
		if (src[i] != quote_type)
			dst[j++] = src[i];
		i++;
	}
	dst[j] = '\0';
	return (dst);
}

char	*remove_quotes_both(char *src, t_minishell *ms)
{
	char	*result;
	int		i;
	int		j;

	if (!src)
		return (NULL);
	result = gc_malloc(ft_strlen(src) + 1, ms);
	i = 0;
	j = 0;
	while (src[i])
	{
		if (src[i] != SINGLE_QUOTE && src[i] != DOUBLE_QUOTE)
			result[j++] = src[i];
		i++;
	}
	result[j] = '\0';
	return (result);
}

int	find_quote_end(char *src, int start, char quote)
{
	int	i;

	i = start + 1;
	while (src[i] && src[i] != quote)
		i++;
	if (src[i] == quote)
		i++;
	return (i);
}

int	find_unquoted_end(char *src, int start)
{
	int	i;

	i = start;
	while (src[i] && src[i] != SINGLE_QUOTE && src[i] != DOUBLE_QUOTE)
		i++;
	return (i);
}
