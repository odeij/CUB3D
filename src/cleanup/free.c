/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 19:19:26 by ojamaled          #+#    #+#             */
/*   Updated: 2026/12/21 09:52:32 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_split(char **arr)
{
	int	i;

	i = 0;
	if (arr == NULL)
		return ;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static void	free_graphics(t_game *game)
{
	int	i;

	if (game->mlx == NULL)
		return ;
	i = 0;
	while (i < 4)
	{
		if (game->textures[i].ptr != NULL)
			mlx_destroy_image(game->mlx, game->textures[i].ptr);
		i++;
	}
	if (game->frame.ptr != NULL)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	if (game->win != NULL)
		mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	game->mlx = NULL;
}

void	free_game(t_game *game)
{
	int	i;

	if (game == NULL)
		return ;
	free_graphics(game);
	i = 0;
	while (i < 4)
	{
		free(game->config.tex_path[i]);
		game->config.tex_path[i] = NULL;
		i++;
	}
	free_split(game->map.grid);
	game->map.grid = NULL;
	free_split(game->lines);
	game->lines = NULL;
}

void	error_exit(t_game *game, char *msg)
{
	ft_putstr_fd("Error\n", 2);
	ft_putendl_fd(msg, 2);
	free_game(game);
	exit(1);
}
