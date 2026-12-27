/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 19:23:51 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/15 03:16:10 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_lines(char *s)
{
	int	i;
	int	count;

	if (!s[0])
		return (0);
	count = 1;
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n' && s[i + 1])
			count++;
		i++;
	}
	return (count);
}

static int	line_len(char *s)
{
	int	len;

	len = 0;
	while (s[len] && s[len] != '\n')
		len++;
	return (len);
}

static char	**split_lines(char *s)
{
	char	**lines;
	int		count;
	int		i;
	int		start;

	count = count_lines(s);
	lines = ft_calloc(count + 1, sizeof(char *));
	if (!lines)
		return (NULL);
	i = 0;
	start = 0;
	while (i < count)
	{
		lines[i] = ft_substr(s, start, line_len(s + start));
		if (!lines[i])
		{
			free_split(lines);
			return (NULL);
		}
		start = start + ft_strlen(lines[i]) + 1;
		i++;
	}
	return (lines);
}

char	**read_file(char *path)
{
	char	*content;
	char	**lines;

	content = read_text(path);
	if (!content)
		return (NULL);
	lines = split_lines(content);
	free(content);
	return (lines);
}
