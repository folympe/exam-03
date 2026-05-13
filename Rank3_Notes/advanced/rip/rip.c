/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rip.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 23:10:30 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/18 00:33:15 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>

int	ft_count(char *str)
{
	int	odd;
	int	count;

	odd = 0;
	count = 0;
	while (*str)
	{
		if (*str == '(')
			odd++;
		if (*str == ')')
		{
			if (odd > 0)
				odd--;
			else
				count++;
		}
		str++;
	}
	return (odd + count);
}

void	ft_solve(char *str, int i, int open, int count)
{
	if (open < 0)
		return ;
	if (!str[i])
	{
		if (open == 0 && count == 0)
			puts(str);
		return ;
	}
	if (str[i] == '(')
	{
		ft_solve(str, i + 1, open + 1, count);
		if (count > 0)
		{
			str[i] = ' ';
			ft_solve(str, i + 1, open, count - 1);
			str[i] = '(';
		}
	}
	else if (str[i] == ')')
	{
		ft_solve(str, i + 1, open - 1, count);
		if (count > 0)
		{
			str[i] = ' ';
			ft_solve(str, i + 1, open, count - 1);
			str[i] = ')';
		}
	}
	else
		ft_solve(str, i + 1, open, count);
}

void	ft_init(char *str)
{
	int	count;

	count = ft_count(str);
	ft_solve(str, 0, 0, count);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	ft_init(argv[1]);
	return (0);
}
