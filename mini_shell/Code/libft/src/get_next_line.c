/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 17:59:06 by mhamedin          #+#    #+#             */
/*   Updated: 2025/08/13 16:24:45 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*fill_buffer(int fd, char *buffer)
{
	char	*tmp_buf;
	ssize_t	byt_read;
	char	*tmp;

	while (!buffer || !ft_strchr (buffer, '\n'))
	{
		tmp_buf = malloc (BUFFER_SIZE + 1);
		if (!tmp_buf)
			return (free(buffer), NULL);
		byt_read = read(fd, tmp_buf, BUFFER_SIZE);
		if (byt_read == -1)
			return (free(tmp_buf), free(buffer), NULL);
		tmp_buf[byt_read] = '\0';
		if (byt_read == 0)
			return (free(tmp_buf), buffer);
		tmp = ft_strjoin (buffer, tmp_buf);
		if (!tmp)
			return (free (buffer), free (tmp_buf), NULL);
		(free (buffer), free (tmp_buf), buffer = tmp);
	}
	return (buffer);
}

char	*make_new_line(char *buffer)
{
	char	*new_line;
	size_t	i;

	i = 0;
	if (!buffer || buffer[0] == '\0')
		return (NULL);
	while (buffer[i] && buffer [i] != '\n')
		i++;
	if (buffer[i] == '\n')
		i++;
	new_line = malloc (i + 1);
	if (!new_line)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		new_line[i] = buffer [i];
		i++;
	}
	if (buffer[i] == '\n')
		new_line[i++] = '\n';
	new_line[i] = '\0';
	return (new_line);
}

char	*rest_line(char *buffer)
{
	char	*rest_line;
	size_t	i;
	size_t	j;

	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
		return (free(buffer), NULL);
	i++;
	if (!buffer[i])
		return (free(buffer), NULL);
	rest_line = malloc (ft_strlen(buffer + i) + 1);
	if (!rest_line)
		return (free(buffer), NULL);
	j = 0;
	while (buffer[i])
		rest_line [j++] = buffer[i++];
	rest_line[j] = 0;
	free (buffer);
	return (rest_line);
}

char	*get_next_line(int fd)
{
	static char	*left_over;
	char		*new_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	left_over = fill_buffer (fd, left_over);
	if (!left_over)
		return (NULL);
	new_line = make_new_line (left_over);
	if (!new_line)
	{
		free (left_over);
		left_over = NULL;
		return (NULL);
	}
	left_over = rest_line (left_over);
	return (new_line);
}
