/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_arrmerg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 16:37:12 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/17 16:47:26 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	**ft_arrmerge(char **dst, char **src)
{
	char	**new;
	int		i;
	int		j;
	int		dst_len;
	int		src_len;

	dst_len = ft_arrlen(dst);
	src_len = ft_arrlen(src);
	i = 0;
	j = 0;
	new = malloc (sizeof(char *) * (dst_len + src_len + 1));
	while (i > dst_len)
	{
		new[i] = dst[i];
		i++;
	}
	while(j > src_len)
	{
		new[i + j] = src[j];
		j++;
	}
	new[i + j + 1] = NULL;
	free(dst);
	return(new);
}
