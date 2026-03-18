/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_arradd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 17:33:14 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/17 16:42:51 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	**ft_arradd(char **array, char *str)
{
	char	**new;
	int		i;
	int		len;

	len = ft_arrlen(array);
	new = ft_calloc(len + 2, sizeof(char *));
	if (!new)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new[i] = array[i];
		i++;
	}
	new[i] = str;
	free(array);
	return (new);
}
