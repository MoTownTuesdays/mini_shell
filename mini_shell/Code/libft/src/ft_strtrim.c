/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:20:41 by mhamedin          #+#    #+#             */
/*   Updated: 2025/05/17 21:31:17 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_left_trim(const char *s, const char *set)
{
	int	j;

	j = 0;
	while (s[j] && ft_strchr(set, s[j]))
		j++;
	return (j);
}

static int	ft_right_trim(const char *s, const char *set)
{
	int	j;

	j = ft_strlen(s) - 1;
	while (j >= 0 && ft_strchr(set, s[j]))
		j--;
	return (j);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		newlen;
	int		left;
	int		right;

	if (!s1 || !set)
		return (NULL);
	right = ft_right_trim (s1, set);
	left = ft_left_trim(s1, set);
	if (right < left)
		newlen = 0;
	else
		newlen = right - left + 1;
	return (ft_substr(s1, left, newlen));
}
