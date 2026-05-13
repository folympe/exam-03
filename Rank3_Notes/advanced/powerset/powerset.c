/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   powerset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 18:51:56 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/24 16:24:50 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "powerset.h"

void	ft_print_tab(int *tab, unsigned int size)
{
	unsigned int	i;

	if (!tab)
		return ;
	i = 0;
	while (i < size)
	{
		if (i > 0)
			printf(" ");
		printf("%d", tab[i]);
		i++;
	}
	printf("\n");
}

int	ft_sum(int *tab, unsigned int size)
{
	int				sum;
	unsigned int	i;

	sum = 0;
	i = 0;
	while (i < size)
		sum += tab[i++];
	return (sum);
}

void	ft_solve(int *s, unsigned int size, unsigned int i, int n, int *current,
			  unsigned int current_size)
{
	if (i == size)
	{
		if (ft_sum(current, current_size) == n)
			ft_print_tab(current, current_size);
		return ;
	}
	else
	{
		ft_solve(s, size, i + 1, n, current, current_size);
		current[current_size] = s[i];
		ft_solve(s, size, i + 1, n, current, current_size + 1);
	}
}

void	ft_parse(char **argv, int **tab, unsigned int size)
{
	unsigned int	i;

	argv += 2;
	i = 0;
	while (i < size)
	{
		(*tab)[i] = atoi(argv[i]);
		i++;
	}
}

int	main(int argc, char **argv)
{
	int	n;
	int	*tab;
	int	*current;

	if (argc < 2)
		return (1);
	n = atoi(argv[1]);
	if (n == 0)
		printf("\n");
	tab = calloc((argc - 2), sizeof(int));
	if (!tab)
		return (1);
	current = calloc((argc - 2), sizeof(int));
	if (!current)
		return (free(tab), 1);
	ft_parse(argv, &tab, (argc - 2));
	ft_solve(tab, (argc - 2), 0, n, current, 0);
	free(tab);
	free(current);
	return (0);
}
