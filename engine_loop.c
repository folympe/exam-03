#include "cub3d.h"

static void	player_move(t_cub *cub, double distance, double angle)
{
	double	dx;
	double	dy;

	dx = cos(cub->plr + angle) * distance;
	dy = -sin(cub->plr + angle) * distance;
	if (fabs(dx) > 1)
		dx = dx / fabs(dx);
	if (fabs(dy) > 1)
		dy = dy / fabs(dy);
	if (cub->grid[(int)cub->ply][(int)(cub->plx + dx)] != TILE_WALL)
		cub->plx += dx;
	else if (dx != 0)
		cub->plx = (int)(cub->plx + dx) + (dx < 0);
	if (cub->grid[(int)(cub->ply + dy)][(int)cub->plx] != TILE_WALL)
		cub->ply += dy;
	else if (dy != 0)
		cub->ply = (int)(cub->ply + dy) + (dy < 0);
}

static void	update_game_state(t_cub *cub)
{
	double	dt;
	double	speed;

	dt = (cub->time.current - cub->time.last_update) / 1000000.0;
	if (dt > 0.05)
		dt = 0.05;
	speed = PL_SPD_MV * dt;
	if (cub->key.w != cub->key.s)
		player_move(cub, speed, cub->key.s * M_PI);
	if (cub->key.a != cub->key.d)
		player_move(cub, speed, M_PI / 2 + cub->key.d * M_PI);
	if (cub->key.left != cub->key.right)
		cub->plr += (cub->key.left - cub->key.right)
			* dt * PL_SPD_ROT;
	cub->time.last_update = cub->time.current;
}

int	engine_loop(t_cub *cub)
{
	long	elapsed;

	cub->time.current = get_time();
	update_game_state(cub);
	elapsed = cub->time.current - cub->time.last_refresh;
	if (elapsed >= REFRESH_RATE_USEC)
	{
		render(cub);
		cub->time.last_refresh = cub->time.current;
		cub->time.frame_count++;
	}
	if (cub->time.current - cub->time.last_fps >= 1000000)
	{
		cub->time.frame_count = 0;
		cub->time.loop_count = 0;
		cub->time.last_fps = cub->time.current;
	}
	cub->time.loop_count++;
	return (0);
}
