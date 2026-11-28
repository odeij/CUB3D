/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:00:00 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/28 12:00:00 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* is_walkable: 1 for the cells the player can stand on */
static int	is_walkable(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
** is_open: 1 if a walkable cell touches the outside of the map.
** - a cell on the border of the grid touches the outside
** - a cell next to a space touches the outside
** - the grid is a rectangle, so the 4 neighbours always exist
**   when the cell is not on the border
*/
static int	is_open(t_map *map, int row, int col)
{
	if (row == 0 || col == 0 || row == map->height - 1
		|| col == map->width - 1)
		return (1);
	return (map->grid[row - 1][col] == ' ' || map->grid[row + 1][col] == ' '
		|| map->grid[row][col - 1] == ' ' || map->grid[row][col + 1] == ' ');
}

/* check_map_closed: error if one walkable cell touches the outside */
void	check_map_closed(t_game *game)
{
	int	row;
	int	col;

	row = 0;
	while (row < game->map.height)
	{
		col = 0;
		while (col < game->map.width)
		{
			if (is_walkable(game->map.grid[row][col])
				&& is_open(&game->map, row, col))
				error_exit(game, "The map is not closed by walls");
			col++;
		}
		row++;
	}
}
