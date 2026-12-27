/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   encounter_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:14:57 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:14:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scare_bonus.h"

static void	track_steps(t_scare *r, t_player *p, t_player old, double dt)
{
	if (r->timer > 0)
	{
		r->timer = fmax(0, r->timer - dt);
		return ;
	}
	r->remaining -= hypot(p->pos_x - old.pos_x, p->pos_y - old.pos_y);
	if (r->remaining > 0)
		return ;
	r->timer = DURATION;
	r->encounter = (r->encounter + 1) % 3;
	r->remaining = 12 + r->encounter * 5;
}

static void	draw_row(t_img *frame, t_effect *fx, int y)
{
	unsigned int	*row;
	double			height;
	int				x;
	int				grain;
	int				color;

	height = (y - WIN_HEIGHT / 2 + fx->bob) / fx->size;
	row = (unsigned int *)(frame->addr + y * frame->line_len);
	x = 0;
	while (x < WIN_WIDTH)
	{
		grain = ((x * 971 ^ y * 1237 ^ (x * y)) & 31);
		color = -1;
		if (fabs(x - fx->offset) < fx->size * 1.75 + grain
			&& y > WIN_HEIGHT / 2 - fx->size * 1.15 - grain)
			color = mask((x - fx->offset) / fx->size, height, fx->kind, grain);
		if (color >= 0)
			row[x] = color;
		else
			row[x] = (row[x] >> 2) & 0x3f3f3f;
		x++;
	}
}

static void	draw_encounter(t_game *g, t_scare *r)
{
	t_effect	fx;
	double		t;
	int			y;

	fx.kind = r->encounter;
	t = DURATION - r->timer;
	fx.size = 34 + 428 * fmin(1, pow(t / 0.38, 3));
	fx.offset = (fx.kind - 1) * (460 - fx.size) * 0.6;
	fx.offset += WIN_WIDTH / 2 + 9 * sin(47 * t);
	fx.bob = 5 * sin(39 * t);
	y = 0;
	while (y < WIN_HEIGHT)
		draw_row(&g->frame, &fx, y++);
}

int	update_frame(t_game *game)
{
	static t_scare	scare = {0, 6, 2};
	t_player		old;
	double			dt;

	if (!scare.timer && !ft_memchr(game->keys, 1, sizeof(game->keys)))
	{
		game->last_frame = 0;
		mlx_loop_hook(game->mlx, NULL, NULL);
		return (0);
	}
	dt = frame_time(game);
	if (dt == 0)
		return (0);
	old = game->player;
	advance_player(game, dt);
	track_steps(&scare, &game->player, old, dt);
	render_frame(game);
	if (scare.timer > 0)
		draw_encounter(game, &scare);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
