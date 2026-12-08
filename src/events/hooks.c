/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:39:07 by hslim             #+#    #+#             */
/*   Updated: 2026/12/05 23:39:08 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

// callback function
int	close_game(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}

static int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	return (0);
}

void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 17, 0, close_game, game);
}
