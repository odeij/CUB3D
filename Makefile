NAME	= cub3D
CC		= cc
CFLAGS	= -Wall -Wextra -Werror

SRC_DIR	= src
OBJ_DIR	= obj
INC_DIR	= includes

LIBFT_DIR	= libft
MLX_DIR		= minilibx

LIBFT	= $(LIBFT_DIR)/libft.a
MLX		= $(MLX_DIR)/libmlx.a

INCLUDES	= -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR) -I/usr/X11/include
LIBS		= -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx \
		  -L/usr/X11/lib -lXext -lX11 -lm

SRC		= main.c \
		  cleanup/free.c \
		  events/hooks.c \
		  events/move.c \
		  parsing/check_file.c \
		  parsing/read_file.c \
		  parsing/parse_elements.c \
		  parsing/parse_color.c \
		  parsing/parse_map.c \
		  parsing/check_map.c \
		  parsing/scene.c \
		  raycasting/init_ray.c \
		  raycasting/dda.c \
		  render/image.c \
		  render/render.c \
		  rooms/interior.c \
		  rooms/surfaces.c \
		  rooms/mask.c \
		  rooms/encounter.c

SRCS	= $(addprefix $(SRC_DIR)/, $(SRC))
OBJS	= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/cub3d.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re

TEST_OBJS = $(filter-out $(OBJ_DIR)/main.o $(OBJ_DIR)/events/%, $(OBJS))

$(OBJ_DIR)/test_rays: tests/test_rays.c $(LIBFT) $(MLX) $(TEST_OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(TEST_OBJS) $(LIBS) -o $@

test: $(OBJ_DIR)/test_rays
	@for map in maps/demo.cub maps/backrooms.cub maps/archive.cub maps/washrooms.cub; do \
		echo "$$map"; $(OBJ_DIR)/test_rays "$$map" || exit 1; \
	done

.PHONY: test
