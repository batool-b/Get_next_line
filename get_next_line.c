/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balbaras <balbaras@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 14:41:54 by balbaras          #+#    #+#             */
/*   Updated: 2026/11/07 09:54:23 by balbaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*gnl_read(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes_read;
	char	*temp;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stash), NULL);
	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buffer), free(stash), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		if (!temp)
			return (free(buffer), free(stash), NULL);
		free(stash);
		stash = temp;
	}
	free(buffer);
	return (stash);
}

static char	*gnl_extract(char *stash)
{
	size_t	len;
	char	*line;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = ft_substr(stash, 0, len);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*next;
	size_t		len;

	if (fd < 0 || BUFFER_SIZE == 0)
		return (free(stash), stash = NULL, NULL);
	stash = gnl_read(fd, stash);
	if (!stash || !*stash)
		return (free(stash), stash = NULL, NULL);
	line = gnl_extract(stash);
	if (!line)
		return (free(stash), stash = NULL, NULL);
	len = ft_strlen(line);
	next = ft_substr(stash, len, ft_strlen(stash) - len);
	if (!next)
		return (free(line), free(stash), stash = NULL, NULL);
	free(stash);
	stash = next;
	if (!*stash)
	{
		free(stash);
		stash = NULL;
	}
	return (line);
}
