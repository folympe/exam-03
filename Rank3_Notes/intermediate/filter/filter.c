/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 13:54:00 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/18 15:20:15 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define _GNU_SOURCE
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

void	ft_filter(const char *str, const char *key)
{
	size_t	key_len;
	size_t	i;
	char	*match;

	key_len = strlen(key);
	while (*str)
	{
		match = memmem(str, strlen(str), key, key_len);
		if (match)
		{
			write(1, str, (match - str));
			i = 0;
			while (i < key_len)
			{
				write(1, "*", 1);
				i++;
			}
			str = match + key_len;
		}
		else
			write(1, str++, 1);
	}
}

int	main(int argc, char **argv)
{
	char	*temp[BUFFER_SIZE];
	char	*buffer;
	char	*res = NULL;
	int		total_read = 0;
	ssize_t	bytes;

	if (argc != 2 || !argv[1][0])
		return (1);
	while ((bytes = read(0, temp, BUFFER_SIZE)) > 0)
	{
		buffer = realloc(res, (total_read + bytes + 1));
		if (!buffer)
			return (perror("realloc"), free(res), 1);
		res = buffer;
		memmove((res + total_read), temp, bytes);
		total_read += bytes;
		res[total_read] = '\0';
	}
	if (bytes < 0)
		return (perror("read"), free(res), 1);
	if (!res)
		return (free(res), 1);
	ft_filter(res, argv[1]);
	free(res);
	return (0);
}
