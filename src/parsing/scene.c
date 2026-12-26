/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:24:15 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:24:15 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* spawn: sets position, direction and camera plane, then clears the cell */
static void	spawn(t_game *game, int x, int y, char c)
{
	t_player	*p;

	p = &game->player;
	p->pos_x = x + 0.5;
	p->pos_y = y + 0.5;
	p->dir_x = (c == 'E') - (c == 'W');
	p->dir_y = (c == 'S') - (c == 'N');
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
	game->map.grid[y][x] = '0';
}

/* find_player: parse_map already checked that there is exactly one player */
static void	find_player(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (ft_strchr("NSEW", game->map.grid[y][x]))
			{
				spawn(game, x, y, game->map.grid[y][x]);
				return ;
			}
			x++;
		}
		y++;
	}
}

void	load_scene(t_game *game, char *path)
{
	int	first;

	if (!check_extension(path))
		error_exit(game, "Expected a .cub file");
	game->config.floor_color = -1;
	game->config.ceiling_color = -1;
	game->lines = read_file(path);
	if (!game->lines)
		error_exit(game, "Cannot read scene");
	first = parse_elements(game);
	parse_map(game, first);
	find_player(game);
	free_split(game->lines);
	game->lines = NULL;
}
