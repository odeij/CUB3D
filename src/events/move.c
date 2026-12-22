/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:14:57 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:14:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <sys/time.h>

static int	can_stand(t_map *map, double x, double y)
{
	if (x < MARGIN || y < MARGIN || x + MARGIN >= map->width
		|| y + MARGIN >= map->height)
		return (0);
	return (map->grid[(int)(y - MARGIN)][(int)(x - MARGIN)] == '0'
		&& map->grid[(int)(y - MARGIN)][(int)(x + MARGIN)] == '0'
		&& map->grid[(int)(y + MARGIN)][(int)(x - MARGIN)] == '0'
		&& map->grid[(int)(y + MARGIN)][(int)(x + MARGIN)] == '0');
}

static void	move_player(t_game *game, double distance)
{
	t_player	*p;
	int			forward;
	int			right;
	double		x;
	double		y;

	p = &game->player;
	forward = game->keys[KEY_W] - game->keys[KEY_S];
	right = game->keys[KEY_D] - game->keys[KEY_A];
	if (forward && right)
		distance /= sqrt(2.0);
	x = p->pos_x + (forward * p->dir_x - right * p->dir_y) * distance;
	y = p->pos_y + (forward * p->dir_y + right * p->dir_x) * distance;
	if (can_stand(&game->map, x, p->pos_y))
		p->pos_x = x;
	if (can_stand(&game->map, p->pos_x, y))
		p->pos_y = y;
}

static void	turn_player(t_player *p, double angle)
{
	double	x;
	double	y;
	double	length;

	x = p->dir_x * cos(angle) - p->dir_y * sin(angle);
	y = p->dir_x * sin(angle) + p->dir_y * cos(angle);
	length = hypot(x, y);
	p->dir_x = x / length;
	p->dir_y = y / length;
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
}

static double	frame_time(t_game *game)
{
	struct timeval	tv;
	double			now;
	double			elapsed;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec + tv.tv_usec / 1000000.0;
	elapsed = now - game->last_frame;
	if (elapsed >= 0 && elapsed < 1.0 / 60.0)
		return (0);
	if (game->last_frame == 0 || elapsed < 0)
		elapsed = 1.0 / 60.0;
	game->last_frame = now;
	return (fmin(elapsed, 0.05));
}

int	update_frame(t_game *game)
{
	double		dt;
	int			turn;
	t_player	old;

	if (!game->rooms.timer && !ft_memchr(game->keys, 1, sizeof(game->keys)))
	{
		game->last_frame = 0;
		mlx_loop_hook(game->mlx, NULL, NULL);
		return (0);
	}
	dt = frame_time(game);
	if (dt == 0)
		return (0);
	turn = game->keys[KEY_RIGHT] - game->keys[KEY_LEFT];
	if (turn)
		turn_player(&game->player, turn * TURN_SPEED * dt);
	old = game->player;
	move_player(game, MOVE_SPEED * dt);
	advance_rooms(game, old, dt);
	render_frame(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
