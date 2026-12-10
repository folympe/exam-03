#include "cub3d.h"

// Gets len minus trailing spaces
// Line can't be empty (s[0] is never \0)
static int	get_truncated_len(char *s)
{
	int	i;

	i = 0;
	while (s[i + 1] && s[i + 1] != '\n')
		i++;
	while (s[i] == ' ')
		i--;
	return (i + 1);
}

// Exits if it finds empty lines in map
static int	get_map_dimensions(t_cub *cub)
{
	t_file	*head;
	int		i;
	int		len;

	i = cub->parse.i;
	head = cub->parse.head;
	if (!head)
		error_parse(cub, ERR_NOMAP, NULL);
	while (head && !ft_str_is_empty(head->line))
	{
		len = get_truncated_len(head->line);
		if (cub->width < len)
			cub->width = len;
		cub->height++;
		head = head->next;
		cub->parse.i++;
	}
	while (head && ft_str_is_empty(head->line))
		head = head->next;
	if (head)
		error_parse(cub, ERR_MAPNEWLINE, NULL);
	cub->parse.i = i;
	return (0);
}

static void	alloc_grid(t_cub *cub)
{
	int	i;

	cub->grid = malloc(sizeof(*cub->grid) * cub->height);
	if (!cub->grid)
		error_out(cub, ERR_MALLOC, NULL);
	i = 0;
	while (i < cub->height)
	{
		cub->grid[i] = cub->map + i * cub->width;
		i++;
	}
}

static void	alloc_map(t_cub *cub)
{
	cub->map = malloc(sizeof(*cub->map) * cub->width * cub->height);
	if (!cub->map)
		error_out(cub, ERR_MALLOC, NULL);
}

// 1. Check for empty lines in map
// 2. Get map dimensions
// 3. Alloc map (1D array)
// 4. Alloc grid (2D virtual array)
// 5. Fill grid (check while filling)
// 6. Clean
void	parse_map(t_cub *cub)
{
	get_map_dimensions(cub);
	alloc_map(cub);
	alloc_grid(cub);
	parse_map_fill(cub, cub->parse.head);
	free_file(cub->parse.file);
	cub->parse.file = NULL;
}
