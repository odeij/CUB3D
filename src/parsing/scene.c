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

static void	spawn(t_game *game, int x, int y, char c)
{
	t_player	*p;

	p = &game->player;
	if (p->dir_x || p->dir_y)
		error_exit(game, "Multiple player starts");
	p->pos_x = x + 0.5;
	p->pos_y = y + 0.5;
	p->dir_x = (c == 'E') - (c == 'W');
	p->dir_y = (c == 'S') - (c == 'N');
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
	game->map.grid[y][x] = '0';
}

static void	copy_row(t_game *game, char *line, int y)
{
	char	*row;
	int		x;

	row = ft_calloc(game->map.width + 1, 1);
	if (!row)
		error_exit(game, "Map allocation failed");
	game->map.grid[y] = row;
	ft_memset(row, ' ', game->map.width);
	x = 0;
	while (line[x])
	{
		row[x] = line[x];
		if (ft_strchr("NSEW", row[x]))
			spawn(game, x, y, row[x]);
		else if (!ft_strchr("01 ", row[x]))
			error_exit(game, "Invalid map character");
		x++;
	}
	if (!ft_strchr(row, '1') && !ft_strchr(row, '0'))
		error_exit(game, "Empty map row");
}

static void	check_enclosure(t_game *game, t_map *map)
{
	int		x;
	int		y;
	char	**g;

	g = map->grid;
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			if (g[y][x] == '0' && (x == 0 || y == 0
				|| x == map->width - 1 || y == map->height - 1
				|| g[y][x - 1] == ' ' || g[y][x + 1] == ' '
				|| g[y - 1][x] == ' ' || g[y + 1][x] == ' '))
				error_exit(game, "Map is open");
			x++;
		}
		y++;
	}
}

static void	build_grid(t_game *game, char **rows)
{
	t_map	*map;
	int		y;
	int		len;

	map = &game->map;
	while (rows[map->height])
	{
		len = ft_strlen(rows[map->height++]);
		if (len > map->width)
			map->width = len;
	}
	map->grid = ft_calloc(map->height + 1, sizeof(char *));
	if (!map->grid)
		error_exit(game, "Map allocation failed");
	y = 0;
	while (y < map->height)
	{
		copy_row(game, rows[y], y);
		y++;
	}
	if (!game->player.dir_x && !game->player.dir_y)
		error_exit(game, "Missing player start");
	check_enclosure(game, map);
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
	if (!game->lines[first])
		error_exit(game, "Missing map");
	build_grid(game, game->lines + first);
	free_split(game->lines);
	game->lines = NULL;
}
