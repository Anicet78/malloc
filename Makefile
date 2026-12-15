CC			= cc
CFLAGS		= -Wall -Wextra -Werror -ggdb -fPIC -O3

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

HEADERS		= headers
SRC_DIR		= srcs
OBJ_DIR		= objs

CFLAGS		+= -I$(HEADERS)

SRC			=	calloc.c free.c malloc.c realloc.c \
				internal/chunks.c internal/grow.c internal/pages.c internal/shrink.c internal/sort.c internal/utils.c internal/zones.c internal/env.c \
				log/show_ex.c log/show.c
OBJ			= $(patsubst %.c, $(OBJ_DIR)/%.o, $(SRC))

TEST_SUBDIR	= tests
TEST_SRC	= test.c test1.c test2.c test3.c test4.c test5.c
TEST_OBJ	= $(patsubst %.c, $(OBJ_DIR)/$(TEST_SUBDIR)/%.o, $(TEST_SRC))
TEST_NAME	= test

ifeq (${HOSTTYPE},)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME		= libft_malloc_${HOSTTYPE}.so

all: $(NAME)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) -shared $(OBJ) $(LIBFT) -o $(NAME)
	@ln -sf $(NAME) libft_malloc.so

$(LIBFT):
	@make -sC $(LIBFT_DIR)

$(OBJ_DIR)/$(TEST_SUBDIR)/%.o: $(SRC_DIR)/$(TEST_SUBDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -O0 -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_NAME): $(LIBFT) $(NAME) $(TEST_OBJ)
	$(CC) $(CFLAGS) $(TEST_OBJ) $(LIBFT) -lbsd -L. -lft_malloc_${HOSTTYPE} -Wl,-rpath,. -ggdb -o $@

clean:
	@printf "\e[1;36mCleaning files\e[0m\n"
	@make clean -sC $(LIBFT_DIR)
	@rm -rf $(OBJ_DIR)
	@rm -rf $(TEST_DIR)

fclean: clean
	@make fclean -sC $(LIBFT_DIR)
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
