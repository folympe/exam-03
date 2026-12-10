#include "cub3d.h"

static void	pixel_put(t_img *img, int x, int y, int color)
{
	char	*pixel;
	int		offset;

	if (x >= WIN_X || y >= WIN_Y || x < 0 || y < 0)
		return ;
	offset = (y * img->llen) + (x * img->bpp / 8);
	pixel = img->addr + offset;
	*(unsigned int *)pixel = (unsigned int)color;
}

static void	octant_circle_draw_full(t_img *img, int x, int y,
		int cx, int cy, int color)
{
	int	pos;
	int	limit;

	pos = -cx;
	while (pos <= cx)
	{
		pixel_put(img, x + pos, y + cy, color);
		pixel_put(img, x + pos, y - cy, color);
		pos++;
	}
	pos = -cy;
	limit = cy;
	while (pos <= limit)
	{
		pixel_put(img, x + pos, y + cx, color);
		pixel_put(img, x + pos, y - cx, color);
		pos++;
	}
}

static void	draw_circle(t_img *img, int x, int y, int radius, int color)
{
	int	error;
	int	delta;
	int	horizontal;
	int	vertical;

	error = radius / 16;
	horizontal = radius;
	vertical = 0;
	while (horizontal >= vertical)
	{
		octant_circle_draw_full(img, x, y,
			horizontal, vertical, color);
		vertical++;
		error += vertical;
		delta = error - horizontal;
		if (delta >= 0)
		{
			error = delta;
			horizontal--;
		}
	}
}

static void	draw_square(t_img *img, int size, int x, int y, int color)
{
	int	row;
	int	col;
	int	end_x;
	int	end_y;

	end_x = x + size;
	end_y = y + size;
	row = y;
	while (row < end_y)
	{
		col = x;
		while (col < end_x)
		{
			pixel_put(img, col, row, color);
			col++;
		}
		row++;
	}
}

void	render(t_cub *cub)
{
	int	cell_size;
	int	start_x;
	int	start_y;
	int	x;
	int	y;
	int	color;

	cell_size = ft_min(WIN_X / cub->width, WIN_Y / cub->height);
	start_x = (WIN_X - cell_size * cub->width) / 2;
	start_y = (WIN_Y - cell_size * cub->height) / 2;
	y = 0;
	while (y < cub->height)
	{
		x = 0;
		while (x < cub->width)
		{
			color = COLOR_OPEN;
			if (cub->grid[y][x] == TILE_WALL)
				color = COLOR_WALL;
			else if (cub->grid[y][x] == TILE_VOID)
				color = COLOR_VOID;
			draw_square(&cub->mlx.img, cell_size,
				start_x + x * cell_size,
				start_y + y * cell_size, color);
			x++;
		}
		y++;
	}
	draw_circle(&cub->mlx.img,
		(int)(cub->plx * cell_size + start_x),
		(int)(cub->ply * cell_size + start_y),
		RADIUS_PLAYER, COLOR_PLAYER);
	mlx_put_image_to_window(cub->mlx.ptr, cub->mlx.win,
		cub->mlx.img.ptr, 0, 0);
}
