/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:00:00 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/28 12:00:00 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** find_map_end: returns the index of the last map line.
** - start is the first line after the 6 elements and the blank lines
** - blank lines after the map are allowed, so they are skipped
** - a blank line inside the map is an error
*/
static int	find_map_end(t_game *game, int start)
{
	int	end;
	int	i;

	if (!game->lines[start])
		error_exit(game, "Missing map");
	end = start;
	while (game->lines[end + 1])
		end++;
	while (end > start && is_blank(game->lines[end]))
		end--;
	i = start;
	while (i <= end)
	{
		if (is_blank(game->lines[i]))
			error_exit(game, "Empty line inside the map");
		i++;
	}
	return (end);
}

/*
** check_line: returns the length of one map line.
** - allowed characters: 0, 1, space, N, S, E, W
** - each N, S, E or W adds 1 to players
*/
static int	check_line(t_game *game, char *line, int *players)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (ft_strchr("NSEW", line[i]))
			(*players)++;
		else if (line[i] != '0' && line[i] != '1' && line[i] != ' ')
			error_exit(game, "Invalid character in the map");
		i++;
	}
	return (i);
}

/*
** build_grid: copies the map lines into map.grid.
** - each row gets map.width characters, filled with spaces first
** - then the line is copied over the spaces
** - result: a rectangle, so every row has the same length
** - grid is made with ft_calloc, so free_split stops at the first
**   NULL row if a malloc fails
*/
static void	build_grid(t_game *game, int start)
{
	int	row;

	game->map.grid = ft_calloc(game->map.height + 1, sizeof(char *));
	if (!game->map.grid)
		error_exit(game, "Memory allocation failed");
	row = 0;
	while (row < game->map.height)
	{
		game->map.grid[row] = malloc(game->map.width + 1);
		if (!game->map.grid[row])
			error_exit(game, "Memory allocation failed");
		ft_memset(game->map.grid[row], ' ', game->map.width);
		game->map.grid[row][game->map.width] = '\0';
		ft_memcpy(game->map.grid[row], game->lines[start + row],
			ft_strlen(game->lines[start + row]));
		row++;
	}
}

/*
** parse_map: start is the value that parse_elements returns.
** - finds the last map line
** - checks the characters, counts the players, finds the width
** - builds the rectangular grid, then checks that walls close it
*/
void	parse_map(t_game *game, int start)
{
	int	end;
	int	i;
	int	len;
	int	players;

	end = find_map_end(game, start);
	players = 0;
	i = start;
	while (i <= end)
	{
		len = check_line(game, game->lines[i], &players);
		if (len > game->map.width)
			game->map.width = len;
		i++;
	}
	if (players != 1)
		error_exit(game, "Map needs exactly one player: N, S, E or W");
	game->map.height = end - start + 1;
	build_grid(game, start);
	check_map_closed(game);
}
