/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_array.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 19:09:52 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/16 20:36:28 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**gc_arradd(char **array, char *str, t_minishell *ms)
{
	char	**new;
	int		i;
	int		len;

	len = ft_arrlen(array);
	new = gc_calloc(len + 2, sizeof(char *), ms);
	if (!new)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new[i] = array[i];
		i++;
	}
	new[i] = str;
	new[i + 1] = NULL;
	return (new);
}

char	**gc_arrmerge(char **dst, char **src, t_minishell *ms)
{
	char	**new;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new = gc_malloc(sizeof(char *) * (ft_arrlen(dst) + ft_arrlen(src) + 1), ms);
	while (i < ft_arrlen(dst))
	{
		new[i] = dst[i];
		i++;
	}
	while (j < ft_arrlen(src))
	{
		new[i + j] = src[j];
		j++;
	}
	new[i + j] = NULL;
	return (new);
}

void	*gc_calloc(size_t nmemb, size_t size, t_minishell *ms)
{
	void	*str;

	if (nmemb == 0 || size == 0)
		return (gc_malloc(0, ms));
	if (size > 0 && nmemb > SIZE_MAX / size)
		return (NULL);
	str = gc_malloc(nmemb * size, ms);
	if (!str)
		return (NULL);
	ft_bzero (str, nmemb * size);
	return (str);
}
