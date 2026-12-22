/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 09:09:03 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/15 09:13:37 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** is_blank walks past spaces. If it lands on '\0',
** the line was empty or only spaces.
*/
static int	is_blank(char *s)
{
	while (*s == ' ')
		s++;
	return (*s == '\0');
}

static int	is_element(char *s)
{
	while (*s == ' ')
		s++;
	return (!ft_strncmp(s, "NO ", 3) || !ft_strncmp(s, "SO ", 3)
		|| !ft_strncmp(s, "WE ", 3) || !ft_strncmp(s, "EA ", 3)
		|| !ft_strncmp(s, "F ", 2) || !ft_strncmp(s, "C ", 2));
}

static void	set_texture(t_game *game, int id, char *rest)
{
	if (game->config.tex_path[id])
		error_exit(game, "Duplicate texture element (NO, SO, WE or EA)");
	game->config.tex_path[id] = ft_strtrim(rest, " ");
	if (!game->config.tex_path[id])
		error_exit(game, "Memory allocation failed");
	if (game->config.tex_path[id][0] == '\0')
		error_exit(game, "Missing texture path");
	if (ft_strchr(game->config.tex_path[id], ' '))
		error_exit(game, "Texture path must not contain spaces");
}

static void	parse_line(t_game *game, char *line)
{
	while (*line == ' ')
		line++;
	if (!ft_strncmp(line, "NO ", 3))
		set_texture(game, TEX_NO, line + 3);
	else if (!ft_strncmp(line, "SO ", 3))
		set_texture(game, TEX_SO, line + 3);
	else if (!ft_strncmp(line, "WE ", 3))
		set_texture(game, TEX_WE, line + 3);
	else if (!ft_strncmp(line, "EA ", 3))
		set_texture(game, TEX_EA, line + 3);
	else if (!ft_strncmp(line, "F ", 2))
		set_color(game, &game->config.floor_color, line + 2);
	else if (!ft_strncmp(line, "C ", 2))
		set_color(game, &game->config.ceiling_color, line + 2);
	else
		error_exit(game, "Unknown element, or map found before all 6 elements");
}

int	parse_elements(t_game *game)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (count < 6 && game->lines[i])
	{
		if (!is_blank(game->lines[i]))
		{
			parse_line(game, game->lines[i]);
			count++;
		}
		i++;
	}
	if (count < 6)
		error_exit(game, "Missing element(s): need NO, SO, WE, EA, F and C");
	while (game->lines[i] && is_blank(game->lines[i]))
		i++;
	if (game->lines[i] && is_element(game->lines[i]))
		error_exit(game, "Duplicate element after the 6 elements");
	return (i);
}
