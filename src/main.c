#include "cub3d.h"

int	main(int ac, char **av)
{
	t_game	game;

	(void)av;
	ft_bzero(&game, sizeof(game));
	if (ac != 2)
		error_exit(&game, "Usage: ./cub3D <map.cub>");
	game.config.floor_color = 0x303030;
	game.config.ceiling_color = 0x87AFC7;
	game.mlx = mlx_init();
	if (game.mlx == NULL)
	{
		printf("Error\nFailed to initialize MLX\n");
		return (1);
	}
	game.win = mlx_new_window(game.mlx, WIN_WIDTH, WIN_HEIGHT, "cub3d");
	if (game.win == NULL)
	{
		mlx_destroy_display(game.mlx);
		free(game.mlx);
		printf("Error\nFailed to create window\n");
		return (1);
	}
	game.frame.ptr = mlx_new_image(game.mlx, WIN_WIDTH, WIN_HEIGHT);
	if (game.frame.ptr == NULL)
		error_exit(&game, "Failed to create frame image");
	game.frame.addr = mlx_get_data_addr(game.frame.ptr, &game.frame.bpp,
		&game.frame.line_len, &game.frame.endian);
	if (game.frame.addr == NULL)
		error_exit(&game, "Failed to access frame pixels");
	game.frame.width = WIN_WIDTH;
	game.frame.height = WIN_HEIGHT;
	if (game.frame.bpp != 32)
		error_exit(&game, "Unsupported image format");
	fill_frame(&game.frame, game.config.ceiling_color, game.config.floor_color);
	mlx_put_image_to_window(game.mlx, game.win, game.frame.ptr, 0, 0);
	setup_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
