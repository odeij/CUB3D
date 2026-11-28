/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 21:04:04 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/21 21:04:04 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../libft/libft.h"
# include "../minilibx/mlx.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <string.h>
# include <errno.h>

# define WIN_WIDTH 1024
# define WIN_HEIGHT 768

# define BUF_SIZE 1024

# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3

# define KEY_W 0
# define KEY_S 1
# define KEY_A 2
# define KEY_D 3
# define KEY_LEFT 4
# define KEY_RIGHT 5

typedef struct s_config
{
	char	*tex_path[4];
	int		floor_color;
	int		ceiling_color;
}	t_config;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_player
{
	float	pos_x;
	float	pos_y;
	float	dir_x;
	float	dir_y;
	float	plane_x;
	float	plane_y;
}	t_player;

/*
** t_img fields:
** - ptr: MLX opaque image pointer
** - addr: raw image memory, byte by byte
** - bpp: bits per pixel
** - line_len: number of bytes in one image row
** - endian: byte order information returned by mlx
*/
typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

/* lines: raw file lines, only used during parsing */
typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		textures[4];
	t_config	config;
	t_map		map;
	t_player	player;
	int			keys[8];
	char		**lines;
}	t_game;

/* cleanup */
/* free_game frees tex_path[0..3], map.grid and lines (MLX: teammate) */
void	free_split(char **arr);
void	free_game(t_game *game);
void	error_exit(t_game *game, char *msg);

/* parsing */
int		check_extension(char *path);
char	**read_file(char *path);
int		parse_elements(t_game *game);
void	set_color(t_game *game, int *slot, char *rest);
int		is_blank(char *s);
void	parse_map(t_game *game, int start);
void	check_map_closed(t_game *game);

#endif
