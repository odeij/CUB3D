/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:15:33 by hslim             #+#    #+#             */
/*   Updated: 2026/12/26 23:15:34 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	load_image(t_game *game, int id)
{
	t_img	*img;
	char	*path;

	img = &game->textures[id];
	path = game->config.tex_path[id];
	if (!valid_xpm(path))
		error_exit(game, "Missing or malformed XPM texture");
	img->ptr = mlx_xpm_file_to_image(game->mlx, path,
			&img->width, &img->height);
	if (!img->ptr || img->width < 1 || img->height < 1)
		error_exit(game, "Cannot load wall texture");
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp,
			&img->line_len, &img->endian);
	if (!img->addr || img->bpp != 32 || img->line_len / 4 < img->width)
		error_exit(game, "Unsupported texture format");
}

void	load_textures(t_game *game)
{
	int	id;

	id = 0;
	while (id < 4)
	{
		load_image(game, id);
		id++;
	}
}

int	wall_face(const t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->step_x > 0)
			return (TEX_WE);
		return (TEX_EA);
	}
	if (ray->step_y > 0)
		return (TEX_NO);
	return (TEX_SO);
}

/* Increasing texture columns must follow the viewer's right-hand side. */
int	wall_column(t_player *p, t_ray *ray, int width)
{
	double	hit;
	int		column;

	if (ray->side == 0)
		hit = p->pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		hit = p->pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	column = (int)((hit - floor(hit)) * width);
	if (column >= width)
		column = width - 1;
	if ((ray->side == 0 && ray->step_x < 0)
		|| (ray->side == 1 && ray->step_y > 0))
		column = width - 1 - column;
	return (column);
}
