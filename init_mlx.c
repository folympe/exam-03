#include "cub3d.h"

static int	open_single_texture(void *mlx, t_img *img, char *filename)
{
	img->ptr = mlx_xpm_file_to_image(
			mlx, filename, &img->width, &img->height);
	if (img->ptr == NULL)
		return (1);
	img->addr = mlx_get_data_addr(
			img->ptr, &img->bpp, &img->llen, &img->endian);
	if (img->addr == NULL)
		return (1);
	return (0);
}

static void	open_all_textures(t_cub *cub)
{
	if (!open_single_texture(cub->mlx.ptr,
			&cub->tex_no, cub->parse.tex_no))
	{
		if (!open_single_texture(cub->mlx.ptr,
				&cub->tex_so, cub->parse.tex_so))
		{
			if (!open_single_texture(cub->mlx.ptr,
					&cub->tex_we, cub->parse.tex_we))
			{
				if (!open_single_texture(cub->mlx.ptr,
						&cub->tex_ea, cub->parse.tex_ea))
					return ;
			}
		}
	}
	error_out(cub, ERR_BADTEX, NULL);
}

static void	free_xpm_filenames(t_cub *cub)
{
	free(cub->parse.tex_no);
	free(cub->parse.tex_so);
	free(cub->parse.tex_we);
	free(cub->parse.tex_ea);
	cub->parse.tex_no = NULL;
	cub->parse.tex_so = NULL;
	cub->parse.tex_we = NULL;
	cub->parse.tex_ea = NULL;
}

void	init_mlx(t_cub *cub)
{
	cub->mlx.ptr = mlx_init();
	if (cub->mlx.ptr == NULL)
		error_out(cub, ERR_MLX, NULL);
	open_all_textures(cub);
	free_xpm_filenames(cub);
	cub->mlx.win = mlx_new_window(
			cub->mlx.ptr, WIN_X, WIN_Y, WIN_NAME);
	if (cub->mlx.win == NULL)
		error_out(cub, ERR_MLX, NULL);
	cub->mlx.img.ptr = mlx_new_image(
			cub->mlx.ptr, WIN_X, WIN_Y);
	if (cub->mlx.img.ptr == NULL)
		error_out(cub, ERR_MLX, NULL);
	cub->mlx.img.addr = mlx_get_data_addr(
			cub->mlx.img.ptr, &cub->mlx.img.bpp,
			&cub->mlx.img.llen, &cub->mlx.img.endian);
	if (cub->mlx.img.addr == NULL)
		error_out(cub, ERR_MLX, NULL);
	cub->mlx.img.width = WIN_X;
	cub->mlx.img.height = WIN_Y;
}
