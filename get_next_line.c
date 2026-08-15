/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jzampier <jzampier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 19:54:23 by jzampier          #+#    #+#             */
/*   Updated: 2026/08/15 04:44:27 by jzampier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*append_buffer(char *buffer, char *internal_buffer)
{
	char	*temp;

	temp = ft_strjoin(buffer, internal_buffer);
	free(buffer);
	return (temp);
}

static char	*read_file(int fd, char *buffer)
{
	int		bytes_read;
	char	*internal_buffer;

	internal_buffer = ft_calloc((BUFFER_SIZE + 1), sizeof(char));
	if (!internal_buffer)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, internal_buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(internal_buffer);
			free(buffer);
			return (NULL);
		}
		internal_buffer[bytes_read] = '\0';
		buffer = append_buffer(buffer, internal_buffer);
		if (ft_strchr(internal_buffer, '\n'))
			break ;
	}
	free(internal_buffer);
	return (buffer);
}

char	*extract_line(char *buffer)
{
	char	*line;
	size_t	i;
	size_t	j;

	i = 0;
	if (!buffer || buffer[0] == '\0')
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		i++;
	line = malloc((i + 1) * sizeof(char));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = buffer[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

char	*get_rest(char *buffer)
{
	char	*rest;
	size_t	i;
	size_t	j;

	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i] || !buffer[i + 1])
		return (free(buffer), NULL);
	rest = malloc((ft_strlen(buffer + i + 1) + 1) * sizeof(char));
	if (!rest)
		return (free(buffer), NULL);
	j = 0;
	while (buffer[i + 1 + j])
	{
		rest[j] = buffer[i + j + 1];
		j++;
	}
	rest[j] = '\0';
	free(buffer);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd <= 0 && BUFFER_SIZE <= 0)
		return (NULL);
	if (!buffer)
		buffer = ft_calloc(1, sizeof(char));
	if (!ft_strchr(buffer, '\n'))
		buffer = read_file(fd, buffer);
	if (!buffer)
		return (free(buffer), NULL);
	line = extract_line(buffer);
	buffer = get_rest(buffer);
	return (line);
}
