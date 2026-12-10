#include "cub3d.h"

static void	skip_newlines(t_cub *cub)
{
	while (cub->parse.head != NULL)
	{
		if (!ft_str_is_empty(cub->parse.head->line))
			break ;
		cub->parse.i++;
		cub->parse.head = cub->parse.head->next;
	}
}

void	parse_file(t_cub *cub)
{
	t_list	*file;

	file = cub->parse.file;
	parse_elems(cub);
	skip_newlines(cub);
	parse_map(cub);
	free_file(file);
	cub->parse.file = NULL;
	cub->parse.head = NULL;
}
