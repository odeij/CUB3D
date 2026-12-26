/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 22:39:11 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 22:39:12 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Save the crossing depth before advancing to the next boundary. */
static void	cross_boundary(t_ray *ray)
{
	if (ray->side_dist_x < ray->side_dist_y)
	{
		ray->side = 0;
		ray->perp_wall_dist = ray->side_dist_x;
		ray->side_dist_x += ray->delta_dist_x;
		ray->map_x += ray->step_x;
	}
	else
	{
		ray->side = 1;
		ray->perp_wall_dist = ray->side_dist_y;
		ray->side_dist_y += ray->delta_dist_y;
		ray->map_y += ray->step_y;
	}
}

int	perform_dda(t_ray *ray, const t_map *map)
{
	char	tile;

	while (1)
	{
		cross_boundary(ray);
		if (ray->map_x < 0 || ray->map_x >= map->width
			|| ray->map_y < 0 || ray->map_y >= map->height)
			return (0);
		tile = map->grid[ray->map_y][ray->map_x];
		if (tile == '1')
			return (1);
		if (tile != '0')
			return (0);
	}
}
