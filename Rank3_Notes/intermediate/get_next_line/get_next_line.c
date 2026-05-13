/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 10:43:44 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/18 12:00:08 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

static char	*ft_strdup(const char *str)
{
	char	*result;
	char	*ptr;
	size_t	size;

	size = ft_strlen(str);
	result = malloc((size + 1) * sizeof(char));
	if (!result)
		return (NULL);
	ptr = result;
	while (*str)
		*ptr++ = *str++;
	*ptr = '\0';
	return (result);
}

static char	*ft_strjoin(const char *first, const char *second)
{
	char	*result;
	char	*ptr;
	size_t	size;

	if (!first || !second)
		return (NULL);
	size = ft_strlen(first) + ft_strlen(second);
	result = malloc((size + 1) * sizeof(char));
	if (!result)
		return (NULL);
	ptr = result;
	while (*first)
		*ptr++ = *first++;
	while (*second)
		*ptr++ = *second++;
	*ptr = '\0';
	return (result);
}

static char	*ft_strchr(const char *str, int ref)
{
	while (*str)
	{
		if ((char)ref == *str)
			return ((char *)str);
		str++;
	}
	if ((char)ref == *str)
		return ((char *)str);
	return (NULL);
}

static char	*ft_substr(const char *str, size_t i, size_t n)
{
	char	*result;
	char	*ptr;

	result = malloc((n - i + 1) * sizeof(char));
	if (!result)
		return (NULL);
	ptr = result;
	while (str[i] && i < n)
		*ptr++ = str[i++];
	*ptr = '\0';
	return (result);
}

static void	ft_add_to_stash(char **stash, char **buffer)
{
	char	*temp;

	if (!*stash)
		*stash = ft_strdup("");
	if (!*stash)
		return ;
	temp = ft_strjoin(*stash, *buffer);
	if (!temp)
	{
		free(*stash);
		*stash = NULL;
		return ;
	}
	free(*stash);
	*stash = temp;
}

static char	*read_to_stash(int fd, char **stash)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read < 0)
		return (free(buffer), free(*stash), *stash = NULL, NULL);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		ft_add_to_stash(stash, &buffer);
		if (ft_strchr(*stash, '\n'))
		{
			free(buffer);
			return (*stash);
		}
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buffer), free(*stash), *stash = NULL, NULL);
	}
	free(buffer);
	return (*stash);
}

static char	*extract_line(char **stash)
{
	char	*line;
	char	*new_line;
	char	*temp;

	if (!stash || !*stash || **stash == '\0')
		return (free(*stash), *stash = NULL, NULL);
	new_line = ft_strchr(*stash, '\n');
	if (new_line)
	{
		line = ft_substr(*stash, 0, (new_line - *stash + 1));
		if (!line)
			return (free(*stash), *stash = NULL, NULL);
		temp = ft_strdup(new_line + 1);
		free(*stash);
		*stash = temp;
		if (temp && *temp == '\0')
			(free(*stash), *stash = NULL);
		return (line);
	}
	line = ft_strdup(*stash);
	free(*stash);
	*stash = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, &stash);
	if (!stash)
		return (NULL);
	line = extract_line(&stash);
	return (line);
}
