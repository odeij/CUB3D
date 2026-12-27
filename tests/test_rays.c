/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_rays.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:24:15 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:24:15 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <assert.h>

static void	check_view(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WIN_WIDTH)
	{
		init_ray(&ray, &game->player, x);
		assert(perform_dda(&ray, &game->map));
		assert(ray.perp_wall_dist > 0 && isfinite(ray.perp_wall_dist));
		assert(game->map.grid[ray.map_y][ray.map_x] == '1');
		x++;
	}
}

static void	test_faces(void)
{
	t_player	p;
	t_ray		r;

	ft_bzero(&p, sizeof(p));
	ft_bzero(&r, sizeof(r));
	p.pos_y = 1.25;
	p.pos_x = 2.25;
	r.step_x = 1;
	assert(wall_face(&r) == TEX_WE && wall_column(&p, &r, 8) == 2);
	r.step_x = -1;
	assert(wall_face(&r) == TEX_EA && wall_column(&p, &r, 8) == 5);
	r.side = 1;
	r.step_y = 1;
	assert(wall_face(&r) == TEX_NO && wall_column(&p, &r, 8) == 5);
	r.step_y = -1;
	assert(wall_face(&r) == TEX_SO && wall_column(&p, &r, 8) == 2);
}

static void	mock_image(t_img *img, int w, int h, int color)
{
	int	x;
	int	y;

	img->width = w;
	img->height = h;
	img->bpp = 32;
	img->line_len = w * 4 + 4;
	img->addr = ft_calloc(h, img->line_len);
	assert(img->addr);
	y = 0;
	while (y < h)
	{
		x = 0;
		while (x < w)
			put_pixel(img, x++, y, color);
		y++;
	}
}

static void	check_frame(t_game *g, t_ray *ray)
{
	int		i;
	char	*center;

	i = 0;
	while (i < 4)
	{
		if (!valid_xpm(g->config.tex_path[i]))
			error_exit(g, "Invalid XPM");
		i++;
	}
	mock_image(&g->frame, WIN_WIDTH, WIN_HEIGHT, 0);
	i = 0;
	while (i < 4)
	{
		mock_image(&g->textures[i], i + 5, 11 - i, i + 1);
		i++;
	}
	render_frame(g);
	center = g->frame.addr + WIN_HEIGHT / 2 * g->frame.line_len;
	center += WIN_WIDTH / 2 * 4;
	assert(*(int *)center == wall_face(ray) + 1);
	while (i > 0)
		free(g->textures[--i].addr);
	free(g->frame.addr);
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_ray	ray;

	assert(argc == 2);
	ft_bzero(&game, sizeof(game));
	load_scene(&game, argv[1]);
	check_view(&game);
	init_ray(&ray, &game.player, WIN_WIDTH / 2);
	assert(perform_dda(&ray, &game.map));
	printf("%d %d %.2f\n", ray.map_x, ray.map_y, ray.perp_wall_dist);
	test_faces();
	check_frame(&game, &ray);
	free_game(&game);
	return (0);
}
