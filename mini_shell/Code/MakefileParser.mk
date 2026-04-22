NAME		= parser_tester

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f

# include your parsing matrix variable
include parsing_matrix.mk

# pass the matrix through -D
CFLAGS		+= -DPARSING_MATRIX='$(PARSING_MATRIX)'

# adjust these paths/files to your project
SRC			= src/parser/ast_new_node.c src/parser/parser.c src/parser/parsing_step.c  \
				src/parser/sem_build.c src/parser/sem_reduce_ast_s_cmd.c src/parser/sem_reduce_ast.c \
				src/parser/sem_reduce_cmd_prefix.c src/parser/sem_reduce_cmd_suffix.c src/parser/sem_reduce_redir.c \
				src/parser/sem_reduce_symbol.c src/parser/sem_reduce_word.c src/parser/sem_utils.c \
				src/parser/t_cmd_word.c src/parser/token_to_semval.c src/parser/utils.c

OBJ			= $(SRC:.c=.o)

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

INCLUDES	= -Iinclude -I$(LIBFT_DIR)

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) $(OBJ) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
		@$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJ)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)

re: fclean all

print-matrix:
	@echo "$(PARSING_MATRIX)"

.PHONY: all clean fclean re print-matrix
