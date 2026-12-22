/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:24:15 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:24:15 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_game(t_game *game)
{
	mlx_loop_hook(game->mlx, NULL, NULL);
	mlx_loop_end(game->mlx);
	return (0);
}

static void	init_graphics(t_game *game)
{
	t_img	*frame;

	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit(game, "Failed to initialize MLX");
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!game->win)
		error_exit(game, "Failed to create window");
	frame = &game->frame;
	frame->width = WIN_WIDTH;
	frame->height = WIN_HEIGHT;
	frame->ptr = mlx_new_image(game->mlx, frame->width, frame->height);
	if (!frame->ptr)
		error_exit(game, "Failed to create frame image");
	frame->addr = mlx_get_data_addr(frame->ptr, &frame->bpp,
			&frame->line_len, &frame->endian);
	if (!frame->addr || frame->bpp != 32)
		error_exit(game, "Unsupported image format");
}

static int	present_frame(t_game *game)
{
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}

int	main(int ac, char **av)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	if (ac != 2)
		error_exit(&game, "Usage: ./cub3D <map.cub>");
	load_scene(&game, av[1]);
	init_graphics(&game);
	init_rooms(&game, av[1]);
	render_frame(&game);
	setup_hooks(&game);
	mlx_expose_hook(game.win, present_frame, &game);
	present_frame(&game);
	mlx_loop(game.mlx);
	free_game(&game);
	return (0);
}
