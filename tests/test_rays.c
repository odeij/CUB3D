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
	game.frame.width = WIN_WIDTH;
	game.frame.height = WIN_HEIGHT;
	game.frame.bpp = 32;
	game.frame.line_len = WIN_WIDTH * 4;
	game.frame.addr = ft_calloc(WIN_HEIGHT, game.frame.line_len);
	assert(game.frame.addr);
	render_frame(&game);
	free(game.frame.addr);
	free_game(&game);
	return (0);
}
