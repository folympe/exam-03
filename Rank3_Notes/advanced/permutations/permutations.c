/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   permutations.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 15:45:37 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/20 16:03:57 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_sort(char *str, int len)
{
	char	temp;
	int		i;
	int		j;

	i = 0;
	while (i < len)
	{
		j = i + 1;
		while (j < len)
		{
			if (str[i] > str[j])
			{
				temp = str[i];
				str[i] = str[j];
				str[j] = temp;
			}
			j++;
		}
		i++;
	}
}

void	ft_permute(char *str, char *buf, int *used, int pos, int len)
{
	int	i;

	if (pos == len)
	{
		buf[pos] = '\0';
		puts(buf);
		return ;
	}
	i = 0;
	while (i < len)
	{
		if (!used[i])
		{
			used[i] = 1;
			buf[pos] = str[i];
			ft_permute(str, buf, used, pos + 1, len);
			used[i] = 0;
		}
		i++;
	}
}

int	ft_init(char *str)
{
	int		len;
	char	*buf;
	int		*used;

	len = ft_strlen(str);
	buf = malloc((len + 1) * sizeof(char));
	if (!buf)
		return (1);
	used = calloc(len, sizeof(int));
	if (!used)
		return (free(buf), 1);
	ft_sort(str, len);
	ft_permute(str, buf, used, 0, len);
	return(free(buf), free(used), 0);
}

int	main(int argc, char **argv)
{
	if (argc != 2 || !argv[1][0])
		return (1);
	return (ft_init(argv[1]));
}
