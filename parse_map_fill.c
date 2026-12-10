#include "cub3d.h"

static double	get_start_angle(char direction)
{
	if (direction == 'E')
		return (0.0);
	if (direction == 'N')
		return (M_PI_2);
	if (direction == 'W')
		return (M_PI);
	if (direction == 'S')
		return (M_PI * 1.5);
	return (-1.0);
}

static int	add_open_tile(t_cub *cub, int x, int y)
{
	int	is_border;

	cub->grid[y][x] = TILE_OPEN;
	is_border = (x == 0 || y == 0
			|| x >= cub->width - 1
			|| y >= cub->height - 1);
	if (is_border)
		return (1);
	if (cub->grid[y][x - 1] == TILE_VOID
		|| cub->grid[y - 1][x - 1] == TILE_VOID
		|| cub->grid[y - 1][x] == TILE_VOID
		|| cub->grid[y - 1][x + 1] == TILE_VOID)
		return (1);
	return (0);
}

static int	add_void_tile(t_cub *cub, int x, int y)
{
	cub->grid[y][x] = TILE_VOID;
	if (y > 0 && cub->grid[y - 1][x] == TILE_OPEN)
		return (1);
	if (x > 0 && cub->grid[y][x - 1] == TILE_OPEN)
		return (1);
	if (x > 0 && y > 0
		&& cub->grid[y - 1][x - 1] == TILE_OPEN)
		return (1);
	if (x < cub->width - 1 && y > 0
		&& cub->grid[y - 1][x + 1] == TILE_OPEN)
		return (1);
	return (0);
}

static void	check_and_fill_tile(t_cub *cub, int x, int y, char c)
{
	if (c == '1')
	{
		cub->grid[y][x] = TILE_WALL;
		return ;
	}
	if (c == ' ')
	{
		if (add_void_tile(cub, x, y))
			error_parse(cub, ERR_NOWALL, NULL);
		return ;
	}
	if (c != '0' && c != 'N' && c != 'S'
		&& c != 'E' && c != 'W')
	{
		ft_fprintf(2, RED "Error" RES ": " YEL "line %d" RES
			": Invalid map tile identifier '%c'\n",
			cub->parse.i, c);
		exit_prog(cub, 1);
	}
	if (c != '0')
	{
		if (cub->plx != 0)
			error_parse(cub, ERR_MANYSPAWN, NULL);
		cub->plr = get_start_angle(c);
		cub->plx = x + 0.5;
		cub->ply = y + 0.5;
	}
	if (add_open_tile(cub, x, y))
		error_parse(cub, ERR_NOWALL, NULL);
}

void	parse_map_fill(t_cub *cub, t_file *file)
{
	int	x;
	int	y;
	int	pos;
	char	tile;

	y = 0;
	while (y != cub->height)
	{
		x = 0;
		pos = 0;
		while (x != cub->width)
		{
			tile = ' ';
			if (file->line[pos] && file->line[pos] != '\n')
				tile = file->line[pos++];
			check_and_fill_tile(cub, x, y, tile);
			x++;
		}
		file = file->next;
		cub->parse.i++;
		y++;
	}
	if (cub->plx == 0)
		error_out(cub, ERR_NOSPAWN, NULL);
}
