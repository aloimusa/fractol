ifeq ($(MAKECMDGOALS),bonus)
NAME := fractol
SRC := main_bonus.c
SRC_DIR := src_bonus
OBJ = $(addprefix $(OBJ_DIR)/,$(SRC:.c=.o))
else
NAME := fractol
SRC := main.c
SRC_DIR := src
OBJ = $(addprefix $(OBJ_DIR)/,$(SRC:.c=.o))
endif

HEADER := include/$(NAME).h
OBJ_DIR := obj
LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

MLX42_DIR := MLX42/build
MLX42 := $(MLX42_DIR)/libmlx42.a

INC := -I./include -I./libft/include -I./MLX42/include/MLX42/
CFLAGS := -Werror
#CFLAGS := -Wall -Wextra -Werror

.PHONY: all clean fclean re bonus

all: $(NAME)

bonus: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(NAME): $(OBJ) $(LIBFT) $(MLX42)
	cc $(CFLAGS) $(OBJ) -L./$(LIBFT_DIR) -L./$(MLX42_DIR) -lft -lm -lmlx42 -lglfw -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER) | $(OBJ_DIR)
	cc $(CFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all
