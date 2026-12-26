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
# include <math.h>
# include <stdio.h>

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
# define MOVE_SPEED 3.0
# define TURN_SPEED 2.0
# define MARGIN 0.15
# define DURATION 0.88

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

typedef struct s_rooms
{
	int		level;
	int		encounter;
	double	remaining;
	double	timer;
}	t_rooms;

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
	t_rooms		rooms;
	int			keys[6];
	double		last_frame;
	char		**lines;
}	t_game;

typedef struct s_ray
{
	double	ray_dir_x;
	double	ray_dir_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	side_dist_x;
	double	side_dist_y;
	double	perp_wall_dist;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
}	t_ray;

/* cleanup */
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
void	load_scene(t_game *game, char *path);

/* raycasting */
void	init_ray(t_ray *ray, const t_player *player, int x);
int		perform_dda(t_ray *ray, const t_map *map);

typedef struct s_effect
{
	double	size;
	double	offset;
	double	bob;
	int		kind;
}	t_effect;

typedef struct s_scan
{
	double	u;
	double	v;
	double	step_u;
	double	step_v;
	int		light;
}	t_scan;

/* themed rooms */
int		shade(unsigned int color, int light);
int		mask(double x, double y, int kind, int grain);
void	init_rooms(t_game *game, char *path);
void	room_surfaces(t_game *game);
void	room_wall(t_game *game, int x, t_ray *ray);
void	advance_rooms(t_game *game, t_player old, double dt);
void	draw_encounter(t_game *game);

/* display */
int		close_game(t_game *game);
int		update_frame(t_game *game);
void	setup_hooks(t_game *game);
void	put_pixel(t_img *img, int x, int y, int color);
void	fill_frame(t_img *img, int ceiling_color, int floor_color);
void	render_frame(t_game *game);

#endif
