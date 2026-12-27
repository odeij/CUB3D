/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:15:33 by hslim             #+#    #+#             */
/*   Updated: 2026/12/26 23:15:34 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Check quoted records before the MLX decoder indexes the palette and rows. */
char	*xpm_record(char **p)
{
	char	*start;
	char	*end;

	while (**p && **p != '"')
	{
		if (!ft_strncmp(*p, "/*", 2))
		{
			end = ft_strnstr(*p + 2, "*/", ft_strlen(*p + 2));
			if (!end)
				return (NULL);
			*p = end + 2;
		}
		else
			(*p)++;
	}
	if (!**p)
		return (NULL);
	start = *p + 1;
	end = ft_strchr(start, '"');
	if (!end)
		return (NULL);
	*end = 0;
	*p = end + 1;
	return (start);
}

static int	field(char **p)
{
	int	n;

	n = 0;
	while (**p == ' ' || **p == '\t')
		(*p)++;
	while (ft_isdigit(**p))
	{
		if (n > 1000000)
			return (0);
		n = n * 10 + *(*p)++ - '0';
	}
	if (**p && **p != ' ' && **p != '\t')
		return (0);
	return (n);
}

static int	check_records(char *p)
{
	t_xpm	xpm;
	char	*line;
	int		ok;

	line = xpm_record(&p);
	if (!line)
		return (0);
	xpm.width = field(&line);
	xpm.height = field(&line);
	xpm.colors = field(&line);
	xpm.cpp = field(&line);
	if (!xpm.width || !xpm.height || !xpm.colors || !xpm.cpp || xpm.cpp > 4
		|| xpm.width > 65535 || xpm.height > 65535
		|| xpm.width > 500000000 / xpm.height
		|| (size_t)xpm.colors > ft_strlen(p) / (xpm.cpp + 6))
		return (0);
	xpm.keys = ft_calloc(2 * xpm.colors, sizeof(char *));
	if (!xpm.keys)
		return (0);
	ok = check_palette(&p, &xpm);
	free(xpm.keys);
	return (ok);
}

int	valid_xpm(char *path)
{
	char	*text;
	int		ok;

	text = read_text(path);
	if (!text)
		return (0);
	ok = check_records(text);
	free(text);
	return (ok);
}
