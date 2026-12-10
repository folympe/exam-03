#include "cub3d.h"

static int	got_all_elems(t_cub *cub)
{
	if (cub->color_f == -1 || cub->color_c == -1)
		return (0);
	if (!cub->parse.tex_no || !cub->parse.tex_so)
		return (0);
	if (!cub->parse.tex_we || !cub->parse.tex_ea)
		return (0);
	return (1);
}

static t_map_elem	check_line_elem_id(t_cub *cub)
{
	char	*id;

	id = cub->parse.split_line[0];
	if (ft_strcmp(id, TEX_NO_STR) == 0)
		return (TEX_NO);
	if (ft_strcmp(id, TEX_SO_STR) == 0)
		return (TEX_SO);
	if (ft_strcmp(id, TEX_WE_STR) == 0)
		return (TEX_WE);
	if (ft_strcmp(id, TEX_EA_STR) == 0)
		return (TEX_EA);
	if (ft_strcmp(id, COLOR_F_STR) == 0)
		return (COLOR_F);
	if (ft_strcmp(id, COLOR_C_STR) == 0)
		return (COLOR_C);
	ft_fprintf(2, RED "Error" RES ": " YEL "line %d" RES
		": Unrecognized element identifier '%s'\n",
		cub->parse.i, id);
	exit_prog(cub, 1);
	return (0);
}

static void	check_line_elem_count(t_cub *cub)
{
	int	count;

	count = 0;
	while (cub->parse.split_line[count] != NULL)
		count++;
	if (count == 2)
		return ;
	if (count == 0 || count == 1)
		error_parse(cub, ERR_FEWELEM, NULL);
	error_parse(cub, ERR_MANYELEM, NULL);
}

static void	read_single_elem(t_cub *cub)
{
	t_map_elem	type;

	check_line_elem_count(cub);
	type = check_line_elem_id(cub);
	if (type >= COLOR_F)
		parse_color(cub, type);
	else
		parse_texture(cub, type);
}

void	parse_elems(t_cub *cub)
{
	t_list	*current;

	current = cub->parse.file;
	cub->parse.i = 1;
	while (current && !got_all_elems(cub))
	{
		cub->parse.head = current;
		if (ft_str_is_empty(current->line) == 0)
		{
			cub->parse.split_line = ft_ssplit(current->line, " \n");
			if (cub->parse.split_line == NULL)
				error_out(cub, ERR_MALLOC, NULL);
			read_single_elem(cub);
			free_strs(cub->parse.split_line);
			cub->parse.split_line = NULL;
		}
		current = current->next;
		cub->parse.i++;
	}
}
