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
#include <X11/keysym.h>

static void	set_key(int code, t_game *game, int held)
{
	if (code == XK_w)
		game->keys[KEY_W] = held;
	else if (code == XK_s)
		game->keys[KEY_S] = held;
	else if (code == XK_a)
		game->keys[KEY_A] = held;
	else if (code == XK_d)
		game->keys[KEY_D] = held;
	else if (code == XK_Left)
		game->keys[KEY_LEFT] = held;
	else if (code == XK_Right)
		game->keys[KEY_RIGHT] = held;
}

static int	key_press(int code, t_game *game)
{
	if (code == XK_Escape)
		return (close_game(game));
	set_key(code, game, 1);
	mlx_loop_hook(game->mlx, update_frame, game);
	return (0);
}

static int	key_release(int code, t_game *game)
{
	set_key(code, game, 0);
	return (0);
}

static int	focus_out(t_game *game)
{
	ft_bzero(game->keys, sizeof(game->keys));
	return (0);
}

void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 3, 1L << 1, key_release, game);
	mlx_hook(game->win, 10, 1L << 21, focus_out, game);
	mlx_hook(game->win, 17, 0, close_game, game);
}
