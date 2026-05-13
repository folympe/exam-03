/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   n_queens.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 17:36:00 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/17 17:52:23 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "n_queens.h"

int	ft_issafe(int *tab, int col, int row)
{
	int	i;

	i = 0;
	while (i < col)
	{
		if (tab[i] == row || tab[i] - row == i - col || tab[i] - row == col - i)
			return (0);
		i++;
	}
	return (1);
}

void	ft_print_tab(int *tab, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (i > 0)
			fprintf(stdout, " ");
		fprintf(stdout, "%d", tab[i++]);
	}
	fprintf(stdout, "\n");
}

void	ft_solve(int *tab, int col, int n)
{
	int	row;

	if (col == n)
	{
		ft_print_tab(tab, n);
		return ;
	}
	row = 0;
	while (row < n)
	{
		if (ft_issafe(tab, col, row))
		{
			tab[col] = row;
			ft_solve(tab, col + 1, n);
		}
		row++;
	}
}

int	main(int argc, char **argv)
{
	int	n;
	int	*tab;

	if (argc != 2)
		return (1);
	n = atoi(argv[1]);
	if (n == 0)
		return (0);
	tab = calloc(n, sizeof(int));
	if (!tab)
		return (fprintf(stderr, "Error: memory allocation failed\n"), 1);
	ft_solve(tab, 0, n);
	free(tab);
	return (0);
}
