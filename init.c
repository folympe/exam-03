#include "cub3d.h"

void	init_hooks(t_cub *cub)
{
	mlx_hook(cub->mlx.win, KeyPress,
		KeyPressMask, key_down_hook, cub);
	mlx_hook(cub->mlx.win, KeyRelease,
		KeyReleaseMask, key_up_hook, cub);
	mlx_hook(cub->mlx.win, ClientMessage,
		1, clientmsg_hook, cub);
	mlx_loop_hook(cub->mlx.ptr, engine_loop, cub);
}

void	init_data(t_cub *cub)
{
	long	start_time;

	ft_memset(cub, 0, sizeof(t_cub));
	start_time = get_time();
	cub->time.last_update = start_time;
	cub->time.last_refresh = start_time;
	cub->time.last_fps = start_time;
	cub->color_c = -1;
	cub->color_f = -1;
	cub->parse.i = 1;
}
