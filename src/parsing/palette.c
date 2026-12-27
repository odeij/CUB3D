/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   palette.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:15:33 by hslim             #+#    #+#             */
/*   Updated: 2026/12/26 23:15:34 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	valid_color(char *s)
{
	int	i;

	if (*s != ' ' && *s != '\t')
		return (0);
	while (*s == ' ' || *s == '\t')
		s++;
	if (*s != 'c' || (s[1] != ' ' && s[1] != '\t'))
		return (0);
	s++;
	while (*s == ' ' || *s == '\t')
		s++;
	if (*s != '#')
		return (*s != 0);
	s++;
	i = 0;
	while (s[i] && ft_strchr("0123456789abcdefABCDEF", s[i]))
		i++;
	if (s[i] && s[i] != ' ' && s[i] != '\t')
		return (0);
	return (i == 3 || i == 6 || i == 9 || i == 12);
}

/* Keep the table at most half full so probing always finds a free slot. */
static int	key_slot(t_xpm *xpm, char *key)
{
	unsigned int	hash;
	int				i;

	hash = 0;
	i = 0;
	while (i < xpm->cpp)
	{
		if (!ft_isprint(key[i]))
			return (-1);
		hash = hash * 31 + key[i++];
	}
	i = hash % (2 * xpm->colors);
	while (xpm->keys[i] && ft_strncmp(xpm->keys[i], key, xpm->cpp))
		i = (i + 1) % (2 * xpm->colors);
	return (i);
}

static int	valid_row(t_xpm *xpm, char *line)
{
	int	x;
	int	slot;

	if (!line || ft_strlen(line) != (size_t)(xpm->width * xpm->cpp))
		return (0);
	x = 0;
	while (x < xpm->width)
	{
		slot = key_slot(xpm, line + x * xpm->cpp);
		if (slot < 0 || !xpm->keys[slot])
			return (0);
		x++;
	}
	return (1);
}

int	check_palette(char **p, t_xpm *xpm)
{
	char	*line;
	int		i;
	int		slot;

	i = 0;
	while (i++ < xpm->colors)
	{
		line = xpm_record(p);
		if (!line || ft_strlen(line) <= (size_t)xpm->cpp
			|| !valid_color(line + xpm->cpp))
			return (0);
		slot = key_slot(xpm, line);
		if (slot < 0 || xpm->keys[slot])
			return (0);
		xpm->keys[slot] = line;
	}
	i = 0;
	while (i++ < xpm->height)
	{
		if (!valid_row(xpm, xpm_record(p)))
			return (0);
	}
	return (1);
}
