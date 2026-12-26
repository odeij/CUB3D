/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_ray.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 22:22:58 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 22:22:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_step_x(t_ray *ray, double pos_x)
{
	ray->step_x = 1;
	if (ray->ray_dir_x < 0)
		ray->step_x = -1;
	if (ray->ray_dir_x == 0)
	{
		ray->delta_dist_x = INFINITY;
		ray->side_dist_x = INFINITY;
		return ;
	}
	ray->delta_dist_x = fabs(1.0 / ray->ray_dir_x);
	if (ray->step_x < 0)
		ray->side_dist_x = (pos_x - ray->map_x) * ray->delta_dist_x;
	else
		ray->side_dist_x = (ray->map_x + 1.0 - pos_x) * ray->delta_dist_x;
}

static void	init_step_y(t_ray *ray, double pos_y)
{
	ray->step_y = 1;
	if (ray->ray_dir_y < 0)
		ray->step_y = -1;
	if (ray->ray_dir_y == 0)
	{
		ray->delta_dist_y = INFINITY;
		ray->side_dist_y = INFINITY;
		return ;
	}
	ray->delta_dist_y = fabs(1.0 / ray->ray_dir_y);
	if (ray->step_y < 0)
		ray->side_dist_y = (pos_y - ray->map_y) * ray->delta_dist_y;
	else
		ray->side_dist_y = (ray->map_y + 1.0 - pos_y) * ray->delta_dist_y;
}

void	init_ray(t_ray *ray, const t_player *player, int x)
{
	double	camera_x;

	camera_x = 2.0 * x / WIN_WIDTH - 1.0;
	ray->ray_dir_x = player->dir_x + player->plane_x * camera_x;
	ray->ray_dir_y = player->dir_y + player->plane_y * camera_x;
	ray->map_x = (int)player->pos_x;
	ray->map_y = (int)player->pos_y;
	init_step_x(ray, player->pos_x);
	init_step_y(ray, player->pos_y);
}
