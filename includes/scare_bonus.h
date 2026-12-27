/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scare_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:14:57 by hslim             #+#    #+#             */
/*   Updated: 2026/12/22 23:14:59 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCARE_BONUS_H
# define SCARE_BONUS_H

# include "cub3d.h"
# define DURATION 0.88

typedef struct s_scare
{
	double	timer;
	double	remaining;
	int		encounter;
}	t_scare;

typedef struct s_effect
{
	double	size;
	double	offset;
	double	bob;
	int		kind;
}	t_effect;

int	mask(double x, double y, int kind, int grain);

#endif
