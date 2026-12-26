/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   interior.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:16:01 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:16:03 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	room_level(char *path)
{
	char	*base;

	base = ft_strrchr(path, '/');
	if (!base)
		base = path;
	else
		base++;
	if (!ft_strncmp(base, "backrooms.cub", 14))
		return (1);
	if (!ft_strncmp(base, "washrooms.cub", 14))
		return (2);
	if (!ft_strncmp(base, "archive.cub", 12))
		return (3);
	return (0);
}

void	init_rooms(t_game *g, char *path)
{
	t_img	*img;

	g->rooms.level = room_level(path);
	if (!g->rooms.level)
		return ;
	g->rooms.remaining = 4 + g->rooms.level;
	img = &g->textures[0];
	img->ptr = mlx_xpm_file_to_image(g->mlx, g->config.tex_path[0],
			&img->width, &img->height);
	if (!img->ptr)
		error_exit(g, "Cannot load room wallpaper");
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line_len,
			&img->endian);
	if (!img->addr || img->bpp != 32)
		error_exit(g, "Invalid room wallpaper");
}

static int	wall_column(t_game *g, t_ray *r)
{
	double	hit;

	hit = g->player.pos_y + r->perp_wall_dist * r->ray_dir_y;
	if (r->side)
		hit = g->player.pos_x + r->perp_wall_dist * r->ray_dir_x;
	return ((hit - floor(hit)) * g->textures[0].width);
}

static int	sample(t_img *img, int tx, int y, double h)
{
	int	ty;

	ty = ((y + 0.5 - WIN_HEIGHT / 2) / h + 0.5) * img->height;
	if (ty >= img->height)
		ty = img->height - 1;
	if (ty < 0)
		ty = 0;
	return (*(unsigned int *)(img->addr + ty * img->line_len + tx * 4));
}

void	room_wall(t_game *g, int x, t_ray *r)
{
	double	h;
	int		light;
	int		tx;
	int		y;
	int		color;

	tx = wall_column(g, r);
	h = WIN_HEIGHT / r->perp_wall_dist;
	light = (248 - 38 * r->side) / (1 + 0.085 * r->perp_wall_dist);
	y = fmax(0, ceil((WIN_HEIGHT - h - 1) / 2));
	while (y < WIN_HEIGHT && y + 0.5 < (WIN_HEIGHT + h) / 2)
	{
		color = sample(&g->textures[0], tx, y, h);
		put_pixel(&g->frame, x, y++, shade(color, light));
	}
}
