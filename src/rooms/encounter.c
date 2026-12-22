/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   encounter.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:15:46 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:15:49 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	advance_rooms(t_game *g, t_player old, double dt)
{
	t_rooms	*r;

	r = &g->rooms;
	if (!r->level)
		return ;
	if (r->timer > 0)
	{
		r->timer = fmax(0, r->timer - dt);
		return ;
	}
	r->remaining -= hypot(g->player.pos_x - old.pos_x,
			g->player.pos_y - old.pos_y);
	if (r->remaining > 0)
		return ;
	r->timer = DURATION;
	r->encounter++;
	r->remaining = 10 + (r->encounter * 7 + r->level * 3) % 13;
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

void	draw_encounter(t_game *g)
{
	t_effect	fx;
	double		t;
	int			y;

	fx.kind = (g->rooms.encounter + g->rooms.level - 2) % 3;
	t = DURATION - g->rooms.timer;
	fx.size = 34 + 428 * fmin(1, pow(t / 0.38, 3));
	fx.offset = (fx.kind - 1) * (460 - fx.size) * 0.6;
	fx.offset += WIN_WIDTH / 2 + 9 * sin(47 * t);
	fx.bob = 5 * sin(39 * t);
	y = 0;
	while (y < WIN_HEIGHT)
		draw_row(&g->frame, &fx, y++);
}
