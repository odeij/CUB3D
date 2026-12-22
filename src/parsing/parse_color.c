/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 10:00:00 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/21 10:00:00 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	read_number(char *s, int *i, char end)
{
	int	value;
	int	digits;

	value = 0;
	digits = 0;
	while (s[*i] == ' ')
		(*i)++;
	while (ft_isdigit(s[*i]))
	{
		value = value * 10 + (s[*i] - '0');
		if (value > 255)
			return (-1);
		digits++;
		(*i)++;
	}
	while (s[*i] == ' ')
		(*i)++;
	if (digits == 0 || s[*i] != end)
		return (-1);
	if (end == ',')
		(*i)++;
	return (value);
}

static int	parse_rgb(char *s)
{
	int	i;
	int	r;
	int	g;
	int	b;

	i = 0;
	r = read_number(s, &i, ',');
	g = read_number(s, &i, ',');
	b = read_number(s, &i, '\0');
	if (r < 0 || g < 0 || b < 0)
		return (-1);
	return ((r << 16) | (g << 8) | b);
}

void	set_color(t_game *game, int *slot, char *rest)
{
	if (*slot != -1)
		error_exit(game, "Duplicate color element (F or C)");
	*slot = parse_rgb(rest);
	if (*slot < 0)
		error_exit(game, "Invalid color: use R,G,B with each value in [0,255]");
}
