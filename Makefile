NAME = cub3D

# ================= COLORS ================= #
DEF_COLOR =		\033[0;39m
BLUE =			\033[0;94m
MAGENTA =		\033[0;95m
CYAN =			\033[0;96m
WHITE =			\033[0;97m
BRIGHT_GREEN =	\033[1;92m

# ================= SOURCES ================= #
SRCS =		main.c  \
			./src/play.c \
			./src/game_loop.c \
			./src/parse/parse.c \
			./src/parse/checker_chars.c \
			./src/parse/cub_file.c \
			./src/gnl/get_next_line.c \
			./src/gnl/get_next_line_utils.c \
			./src/inputs/inputs.c \
			./src/aux/map_dimmenssions.c \
			./src/aux/file_to_arr.c \
			./src/aux/allocate_map.c \
			./src/process_map/init_map.c \
			./src/process_map/background.c \
			./src/process_map/sand.c \
			./src/textures/textures.c \
			./src/minimap/minimap.c \
			./src/minimap/bigmap.c \
			./src/minimap/draw_utils.c \
			./src/minimap/arrow.c \
			./src/movement/player.c \
			./src/movement/moves.c \
			./src/movement/doors.c \
			./src/movement/stamina.c \
			./src/ui/font.c \
			./src/ui/keynames.c \
			./src/ui/layout.c \
			./src/ui/hit.c \
			./src/ui/slider.c \
			./src/ui/click.c \
			./src/ui/crosshair_opts.c \
			./src/render/crosshair.c \
			./src/ui/menu.c \
			./src/ui/settings.c \
			./src/ui/pause.c \
			./src/parse/expand_map.c \
			./src/raycast/dda.c \
			./src/raycast/raycast.c \
			./src/parse/closed_map.c \
			./src/render/render.c \
			./src/render/hud.c \
			./src/weapon/sprite.c \
			./src/weapon/sprite_flat.c \
			./src/weapon/weapon.c \
			./src/weapon/weapon_anim.c \
			./src/weapon/weapon_draw.c \
			./src/weapon/weapon_hud.c \
			./src/weapon/inventory.c \
			./src/weapon/fists.c \
			./src/weapon/hotbar.c \
			./src/aux/free.c 

# ================= DIRECTORIES ================= #
OBJ_DIR = objects

# ================= OBJECTS ================= #
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# ================= COMPILER ================= #
CC = gcc
RM = rm -rf
CFLAGS = -Wall -Wextra -Werror -O2 -MMD -I./inc -I./src/Libft -I./mlx -std=gnu89

# ================= LIBRARIES ================= #
LIB = -L./mlx -lmlx -lXext -lX11 -lm -L./src/Libft -lft

# ================= RULES ================= #
all: $(NAME)

-include $(DEPS)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	@echo "\n$(BRIGHT_GREEN)Compiling libft ✓$(DEF_COLOR)"
	@make -C ./src/Libft --no-print-directory > /dev/null

	@echo "\n$(BRIGHT_GREEN)Compiling MiniLibX ✓$(DEF_COLOR)"
	@make -C ./mlx --no-print-directory > /dev/null 2>&1

	@$(CC) $(OBJS) $(LIB) -o $(NAME) -no-pie
	@echo "\n$(BRIGHT_GREEN)Created $(NAME) ✓$(DEF_COLOR)\n"

clean:
	@make -C ./mlx clean --no-print-directory > /dev/null
	@make -C ./src/Libft clean --no-print-directory > /dev/null
	@$(RM) $(OBJ_DIR)
	@echo "\n$(BRIGHT_GREEN)Objects cleaned ✓$(DEF_COLOR)\n"

fclean: clean
	@make -C ./src/Libft fclean --no-print-directory > /dev/null
	@$(RM) $(NAME)
	@echo "\n$(BRIGHT_GREEN)Executable cleaned ✓$(DEF_COLOR)\n"

re: fclean all

.PHONY: all clean fclean re
