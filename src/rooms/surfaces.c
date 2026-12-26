/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   surfaces.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:24:15 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:24:15 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	shade(unsigned int color, int light)
{
	unsigned int	rb;
	unsigned int	green;

	rb = ((color & 0xff00ff) * light >> 8) & 0xff00ff;
	green = ((color & 0xff00) * light >> 8) & 0xff00;
	return (rb | green);
}

static int	ceiling(int color, int u, int v, int light)
{
	int	x;
	int	y;

	x = u & 63;
	y = v & 63;
	if (x < 2 || y < 2)
		return (shade(color, light * 3 / 5));
	if ((u & 127) < 64 && (v & 127) < 64 && x > 6 && x < 58
		&& y > 15 && y < 49)
	{
		if (x < 9 || x > 55 || y < 18 || y > 46 || y == 32)
			return (shade(color, light / 2));
		return (shade(0xfffee2, 190 + light / 4));
	}
	return (shade(color, light));
}

static void	draw_scan(t_game *g, t_scan *s, int y)
{
	int	x;
	int	grain;
	int	light;

	x = 0;
	while (x < WIN_WIDTH)
	{
		grain = (((int)s->u * 73 ^ (int)s->v * 151) & 31) - 15;
		if (g->rooms.level == 2
			&& (!((int)s->u & 15) || !((int)s->v & 15)))
			grain = -58;
		light = s->light * (224 + grain) / 256;
		put_pixel(&g->frame, x, WIN_HEIGHT / 2 + y,
			shade(g->config.floor_color, light));
		put_pixel(&g->frame, x, WIN_HEIGHT / 2 - 1 - y,
			ceiling(g->config.ceiling_color, s->u, s->v, s->light));
		s->u += s->step_u;
		s->v += s->step_v;
		x++;
	}
}

void	room_surfaces(t_game *g)
{
	t_player	*p;
	t_scan		s;
	double		d;
	int			y;

	p = &g->player;
	y = 0;
	while (y < WIN_HEIGHT / 2)
	{
		d = (WIN_HEIGHT * 0.5) / (y + 0.5);
		s.light = 245.0 / (1.0 + d * 0.09);
		s.u = 64 * (p->pos_x + d * (p->dir_x - p->plane_x));
		s.v = 64 * (p->pos_y + d * (p->dir_y - p->plane_y));
		s.step_u = 128 * d * p->plane_x / WIN_WIDTH;
		s.step_v = 128 * d * p->plane_y / WIN_WIDTH;
		draw_scan(g, &s, y++);
	}
}
