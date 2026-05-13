#include "tsp.h"

void    ft_swap(int *a, int *b)
{
        int     temp;

        temp = *a;
        *a = *b;
        *b = temp;
}

float   ft_get_distance(t_tsp a, t_tsp b)
{
        float   dx;
        float   dy;

        dx = a.x - b.x;
        dy = a.y - b.y;
        return (sqrtf(dx * dx + dy * dy));
}

void    ft_permute(t_tsp *tab, int *perm, int start,
                                int end, float current, float *best)
{
        int     i;

        if (current >= *best)
                return ;
        if (start == end)
        {
                if (current +
                        ft_get_distance(tab[perm[end - 1]], tab[perm[0]]) < *best)
                        *best = current + ft_get_distance(tab[perm[end - 1]], tab[perm[0]]);
                return ;
        }
        i = start;
        while (i < end)
        {
                ft_swap(&perm[start], &perm[i]);
                ft_permute(tab, perm, start + 1, end,
                        (current + ft_get_distance(tab[perm[start - 1]], tab[perm[start]])), best);
                ft_swap(&perm[start], &perm[i]);
                i++;
        }
}

int     main(void)
{
        float   best;
        t_tsp   tab[11];
        int             perm[11];
        int             n = 0;

        while (n < 11 && fscanf(stdin, "%f, %f", &tab[n].x, &tab[n].y) == 2)
        {
                perm[n] = n;
                n++;
        }
        best = 1e30f;
        if (n == 0)
                return (1);
        if (n == 1)
                return (fprintf(stdout, "%.2f\n", 0.00), 0);
        ft_permute(tab, perm, 1, n, 0, &best);
        fprintf(stdout, "%.2f\n", best);
        return (0);
}
