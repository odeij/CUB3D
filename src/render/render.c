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

static int	sample(t_img *img, int tx, int y, double height)
{
	int		ty;
	char	*pixel;

	ty = ((y + 0.5 - WIN_HEIGHT / 2) / height + 0.5) * img->height;
	if (ty >= img->height)
		ty = img->height - 1;
	if (ty < 0)
		ty = 0;
	pixel = img->addr + ty * img->line_len + tx * (img->bpp / 8);
	return (*(unsigned int *)pixel);
}

/* Clip screen coordinates only. The full height controls texture scaling. */
static void	draw_wall(t_game *game, int x, t_ray *ray)
{
	t_img	*img;
	double	height;
	int		tx;
	int		y;
	int		end;

	img = &game->textures[wall_face(ray)];
	tx = wall_column(&game->player, ray, img->width);
	height = WIN_HEIGHT / fmax(ray->perp_wall_dist, 0.000001);
	y = fmax(0, ceil((WIN_HEIGHT - height - 1) / 2));
	end = fmin(WIN_HEIGHT, ceil((WIN_HEIGHT + height - 1) / 2));
	while (y < end)
	{
		put_pixel(&game->frame, x, y, sample(img, tx, y, height));
		y++;
	}
}

void	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	fill_frame(&game->frame, game->config.ceiling_color,
		game->config.floor_color);
	x = 0;
	while (x < WIN_WIDTH)
	{
		init_ray(&ray, &game->player, x);
		if (!perform_dda(&ray, &game->map))
			error_exit(game, "Ray left the map");
		draw_wall(game, x, &ray);
		x++;
	}
}
