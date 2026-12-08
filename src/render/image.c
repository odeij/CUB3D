/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:38:56 by hslim             #+#    #+#             */
/*   Updated: 2026/12/05 23:38:57 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

void put_pixel(t_img *img, int x, int y, int color)
{
    char *pixel;

    if (x < 0 || y < 0 || x >= img->width || y >= img->height)
        return ;

    pixel = img->addr + y *img->line_len + x * (img->bpp / 8);
    *(unsigned int *)pixel = (unsigned int)color;

}

void	fill_frame(t_img *img, int ceiling_color, int floor_color)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < img->height)
	{
		color = ceiling_color;
		if (y >= img->height / 2)
			color = floor_color;
		x = 0;
		while (x < img->width)
		{
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
}
