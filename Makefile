NAME	= cub3D
BONUS	= cub3D_bonus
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
		  events/update.c \
		  parsing/check_file.c \
		  parsing/read_file.c \
		  parsing/read_text.c \
		  parsing/parse_elements.c \
		  parsing/parse_color.c \
		  parsing/scene.c \
		  raycasting/init_ray.c \
		  raycasting/dda.c \
		  render/image.c \
		  render/render.c \
		  render/textures.c \
		  parsing/xpm.c \
		  parsing/palette.c

OBJS	= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

all: $(NAME)

SCARE_OBJS = $(OBJ_DIR)/bonus/encounter_bonus.o $(OBJ_DIR)/bonus/mask_bonus.o
BONUS_OBJS = $(filter-out $(OBJ_DIR)/events/update.o,$(OBJS)) $(SCARE_OBJS)

bonus: $(BONUS)

$(SCARE_OBJS): $(INC_DIR)/scare_bonus.h

$(BONUS): $(LIBFT) $(MLX) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBS) -o $(BONUS)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/cub3d.h libft/libft.h minilibx/mlx.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT): $(wildcard libft/*.c) libft/libft.h libft/Makefile
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	@if test -f $(MLX_DIR)/Makefile.gen; then $(MAKE) -C $(MLX_DIR) clean; fi

fclean: clean
	rm -f $(NAME) $(BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re bonus

TEST_OBJS = $(filter-out $(OBJ_DIR)/main.o $(OBJ_DIR)/events/%, $(OBJS))

$(OBJ_DIR)/test_rays: tests/test_rays.c $(LIBFT) $(MLX) $(TEST_OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(TEST_OBJS) $(LIBS) -o $@

test: $(OBJ_DIR)/test_rays
	@for map in maps/backrooms.cub maps/demo.cub maps/compass.cub maps/gallery.cub; do \
		echo "$$map"; $(OBJ_DIR)/test_rays "$$map" || exit 1; \
	done
	@sh tests/invalid.sh $(OBJ_DIR)/test_rays

.PHONY: test
