#include "cub3d.h"

void	parse_texture(t_cub *cub, t_map_elem elem_type)
{
	char	**texture;
	char	*filename;

	texture = NULL;
	if (elem_type == TEX_NO)
		texture = &cub->parse.tex_no;
	else if (elem_type == TEX_SO)
		texture = &cub->parse.tex_so;
	else if (elem_type == TEX_WE)
		texture = &cub->parse.tex_we;
	else if (elem_type == TEX_EA)
		texture = &cub->parse.tex_ea;
	if (texture == NULL || *texture != NULL)
		error_parse_duplicate(cub, cub->parse.split_line[0]);
	filename = ft_strdup(cub->parse.split_line[1]);
	if (filename == NULL)
		error_out(cub, ERR_MALLOC, NULL);
	*texture = filename;
}
