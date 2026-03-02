/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dhde-lim <dhde-lim@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 23:30:21 by dhde-lim          #+#    #+#             */
/*   Updated: 2026/03/01 20:53:24 by dhde-lim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_strdup(const char *s)
{
	char	*str;
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	str = (char *)malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!str)
		return (NULL);
	while (s[i])
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

static char	*clean_stash(char *stash, int index)
{
	char	*new_stash;
	size_t	i;
	size_t	j;

	if (!stash[index])
		return (free(stash), NULL);
	new_stash = malloc(sizeof(char) * (ft_strlen(stash) - index + 1));
	if (!new_stash)
		return (free(stash), NULL);
	i = index;
	j = 0;
	while (stash[i])
		new_stash[j++] = stash[i++];
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

static char	*get_line(char *stash, int *index)
{
	char	*line;
	size_t	i;

	*index = 0;
	while (stash[*index])
	{
		if (stash[*index] == '\n')
		{
			(*index)++;
			break ;
		}
		(*index)++;
	}
	line = (char *)malloc(*index + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < (size_t) * index)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_and_join(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;
	char	*tmp;

	buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(stash, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), NULL);
		buffer[bytes] = '\0';
		if (!stash)
			stash = ft_strdup("");
		tmp = ft_strjoin(stash, buffer);
		free(stash);
		stash = tmp;
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			index;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_join(fd, stash);
	if (!stash || !stash[0])
		return (free(stash), stash = NULL, NULL);
	line = get_line(stash, &index);
	stash = clean_stash(stash, index);
	return (line);
}
