/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_text.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hslim <hslim@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:15:33 by hslim             #+#    #+#             */
/*   Updated: 2026/12/26 23:15:34 by hslim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*grow(char *data, size_t size, size_t *capacity)
{
	char	*next;

	*capacity *= 2;
	next = malloc(*capacity);
	if (next)
		ft_memcpy(next, data, size);
	free(data);
	return (next);
}

static char	*read_all(int fd)
{
	char	*data;
	size_t	size;
	size_t	capacity;
	int		n;

	size = 0;
	capacity = BUF_SIZE + 1;
	data = malloc(capacity);
	while (data)
	{
		n = read(fd, data + size, BUF_SIZE);
		if (n < 0 || ft_memchr(data + size, 0, n))
			return (free(data), NULL);
		if (n == 0)
		{
			data[size] = 0;
			return (data);
		}
		size += n;
		if (size + BUF_SIZE >= capacity)
			data = grow(data, size, &capacity);
	}
	return (NULL);
}

char	*read_text(char *path)
{
	int		fd;
	char	*content;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	content = read_all(fd);
	close(fd);
	return (content);
}
