/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 17:14:39 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/19 21:00:41 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_str_arr(char **arr)
{
	size_t	i;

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

char	*remove_quote(char *src, int quote_type, t_minishell *sh)
{
	size_t	i;
	size_t	j;
	char	*dst;

	if (!src)
		return (NULL);

	dst = gc_malloc(ft_strlen(src) + 1, sh);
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

char	*remove_quotes_both(char *src, t_minishell *sh)
{
	char	*result;
	int		i;
	int		j;

	if (!src)
		return (NULL);
	result = gc_malloc(ft_strlen(src) + 1, sh);
	if (!result)
		return (NULL);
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
