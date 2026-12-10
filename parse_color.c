#include "cub3d.h"

static int	get_color(char *s, int *to_fill)
{
	unsigned char	rgb[3];
	int				pos;
	int				value;

	pos = 0;
	value = 0;
	while (value < 3)
	{
		if (ft_atox(s + pos, NULL, &rgb[value],
				sizeof(rgb[value]) | ATOX_U | ATOX_TR) < 0)
			return (1);
		while (s[pos] && s[pos] != ',')
			pos++;
		if (value < 2)
		{
			if (s[pos] != ',')
				return (1);
			pos++;
		}
		value++;
	}
	*to_fill = ((int)rgb[0] << 16)
		| ((int)rgb[1] << 8)
		| (int)rgb[2];
	return (0);
}

static void	parse_color(t_cub *cub, t_map_elem elem_type)
{
	int	*color;

	color = NULL;
	if (elem_type == COLOR_F)
		color = &cub->color_f;
	else if (elem_type == COLOR_C)
		color = &cub->color_c;
	if (*color != -1)
		error_parse_duplicate(cub, cub->parse.split_line[0]);
	if (get_color(cub->parse.split_line[1], color) != 0)
		error_parse(cub, ERR_BADCOLOR, NULL);
}
