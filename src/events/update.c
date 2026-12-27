/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:14:57 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:14:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	update_frame(t_game *game)
{
	double	dt;

	if (!ft_memchr(game->keys, 1, sizeof(game->keys)))
	{
		game->last_frame = 0;
		mlx_loop_hook(game->mlx, NULL, NULL);
		return (0);
	}
	dt = frame_time(game);
	if (dt == 0)
		return (0);
	advance_player(game, dt);
	render_frame(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
