/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:15:33 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:15:34 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	wall_color(const t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->step_x > 0)
			return (0xC96343);
		return (0xF0AB66);
	}
	if (ray->step_y > 0)
		return (0x427487);
	return (0x65A9AB);
}

static void	draw_wall(t_img *frame, int x, const t_ray *ray)
{
	int	line_height;
	int	draw_start;
	int	draw_end;
	int	color;

	line_height = frame->height;
	if (ray->perp_wall_dist > 1.0)
		line_height = (int)(frame->height / ray->perp_wall_dist);
	if (line_height < 1)
		line_height = 1;
	draw_start = (frame->height - line_height) / 2;
	draw_end = draw_start + line_height;
	color = wall_color(ray);
	while (draw_start < draw_end)
		put_pixel(frame, x, draw_start++, color);
}

void	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	if (game->rooms.level)
		room_surfaces(game);
	else
		fill_frame(&game->frame, game->config.ceiling_color,
			game->config.floor_color);
	x = 0;
	while (x < WIN_WIDTH)
	{
		init_ray(&ray, &game->player, x);
		if (!perform_dda(&ray, &game->map))
			error_exit(game, "Ray left the map");
		if (game->rooms.level)
			room_wall(game, x, &ray);
		else
			draw_wall(&game->frame, x, &ray);
		x++;
	}
	if (game->rooms.timer > 0)
		draw_encounter(game);
}
