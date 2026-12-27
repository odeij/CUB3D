/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mask_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:14:57 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:14:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scare_bonus.h"

static int	eye(double x, double y, int kind)
{
	double	dist;

	dist = x * x + y * y;
	if (dist < 0.00032)
		return (0xffffff);
	if (dist < 0.003 && kind == 2)
		return (0xff3622);
	if (dist < 0.006 && dist > 0.004)
		return (0xe9dbaf);
	if (dist < 0.024)
		return (0x050305);
	return (0x161014);
}

static int	grin(double x, double y, int kind, int grain)
{
	double	top;
	double	bottom;
	double	tooth;

	top = 0.33 - 0.65 * x * x;
	bottom = 0.64 - 1.65 * x * x;
	if (kind == 1)
		bottom += 0.28 - x * x;
	if (x > 0.55 || y < top || y > bottom)
		return (-1);
	tooth = fabs(x * 19 - floor(x * 19) - 0.5);
	if (tooth < 0.43 && (y < top + 0.13 - tooth * 0.22
			|| y > bottom - 0.1 + tooth * 0.18))
		return ((162 + grain * 2) * 0x010100 + 105 + grain);
	if (y < top + 0.04 || y > bottom - 0.04)
		return (0x430e0a);
	return (0x060205);
}

int	mask(double x, double y, int kind, int grain)
{
	double	d;
	double	ex;
	double	ey;
	int		mouth;
	int		value;

	ex = fabs(x) - 0.31;
	ey = y + 0.16 + x * 0.10;
	x = fabs(x);
	d = x * x * (1.55 + y * 0.60) + y * y;
	if (d > 1.23 + grain * 0.005 && !(y > 0.74 && x < 0.24)
		&& !(y > 1.21 && x < (y - 1.21) * 2.6 + 0.35))
		return (-1);
	if (d > 1.02)
		return (0x070609);
	if (ex * ex + ey * ey * 1.6 < 0.058)
		return (eye(ex, ey, kind));
	mouth = grin(x, y, kind, grain);
	if (mouth >= 0)
		return (mouth);
	if (kind == 0 || (y > -0.12 && y < 0.34 && fabs(ex) < 0.012)
		|| (fabs(x - 0.052) < 0.024 && fabs(y - 0.178) < 0.04))
		return (0x0c090a);
	value = 18 + (1.03 - d) * 128 + grain;
	return (value * 0x010100 + value * 3 / 4);
}
