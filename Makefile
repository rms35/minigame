NAME=build/minigame

CC	= cc
CFLAGS = -Wall -Wextra -Werror -Wfloat-equal -Wundef -Wstrict-prototypes \
-Winit-self -Wuninitialized -O0  -g3 -fsanitize=address,leak -MMD -lSDL3 -lSDL3_image

SRC_DIR     = src
INC_DIR		= includes
OBJ_DIR		= obj
BUILD_DIR	= build

INCLUDES	= -I$(INC_DIR)
SRC_FILES	= main.c\
				events.c\
				state.c\
				assets.c\
				render.c\
				load_maps.c\
				validate_maps.c\
				get_map_files.c

SRCS		= $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/src/%.o)
DEPS        = $(OBJS:.o=.d)

RM			= rm -rf

all: $(NAME)

$(NAME): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/src/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)

fclean: clean
	@$(RM) $(BUILD_DIR)

re:  fclean all

.PHONY: all clean fclean re

-include $(DEPS)