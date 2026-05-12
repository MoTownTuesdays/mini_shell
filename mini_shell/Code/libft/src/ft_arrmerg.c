/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_arrmerg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 16:37:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/12 19:16:10 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	**ft_arrmerge(char **dst, char **src)
{
	char	**new;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new = malloc (sizeof(char *) * (ft_arrlen(dst) + ft_arrlen(src) + 1));
	if (!new)
		return (NULL);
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
	//free(dst);
	//free(src);
	return (new);
}
