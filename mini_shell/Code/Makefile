# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/25 18:28:42 by kisjulia          #+#    #+#              #
#    Updated: 2026/05/05 16:35:38 by kisjulia         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minshell
CC = cc
CFALGS = -Wall -Wextra -Werror -g
RM = rm -f

# include your parsing matrix variable
include parsing_matrix.mk

# pass the matrix through -D
CFLAGS		+= -DPARSING_MATRIX='$(PARSING_MATRIX)'

INCLUDES = -Iinclude -Ilibft
LIBFT = libft/libft.a
SRC = src/builtins/export_utils_2.c \
src/builtins/export_utils.c \
src/builtins/ft_cd.c \
src/builtins/ft_echo.c \
src/builtins/ft_env.c \
src/builtins/ft_exit.c \
src/builtins/ft_export.c \
src/builtins/ft_pwd.c \
src/builtins/ft_unset.c \
src/builtins/var_list_utils.c \
src/error/errors.c \
src/exec/assign_utils.c \
src/exec/builtin_utils.c \
src/exec/env_utils.c \
src/exec/env_utils_2.c \
src/exec/exec_binary.c \
src/exec/exec_cmd.c \
src/exec/exec_pipe_utils.c \
src/exec/exec_pipeline.c \
src/exec/exec_subshell.c \
src/exec/exec.c \
src/exec/redir_utils.c \
src/expand/expand_cmd.c \
src/expand/expand_dollar_util.c \
src/expand/expand_dollar.c \
src/expand/expand_quoted_mix.c \
src/expand/expand_quoted.c \
src/expand/expand_redir.c \
src/expand/expand_t_word_arr.c \
src/expand/expand.c \
src/expand/utils.c \
src/garbage_collector/gc_memory.c \
src/garbage_collector/gc_split.c \
src/garbage_collector/gc_str_utils.c \
src/garbage_collector/gc_utils.c \
src/init/env_utils.c \
src/init/init.c \
src/lexer/input_handling.c \
src/lexer/lexer_utils.c \
src/lexer/lexer.c \
src/lexer/operators.c \
src/main/cleanup.c \
src/main/main.c \
src/parser/ast_new_node_pipe.c \
src/parser/ast_new_node.c \
src/parser/parser.c \
src/parser/parsing_step.c \
src/parser/sem_build.c \
src/parser/sem_reduce_ast_s_cmd.c \
src/parser/sem_reduce_ast.c \
src/parser/sem_reduce_cmd_prefix.c \
src/parser/sem_reduce_cmd_suffix.c \
src/parser/sem_reduce_redir.c \
src/parser/sem_reduce_symbol.c \
src/parser/sem_reduce_word.c \
src/parser/token_to_semval.c \
src/parser/utils_cmd_word.c \
src/parser/utils_get_row.c \
src/parser/utils_parser.c \
src/parser/utils_sem.c \
src/signals/heredoc_signals.c \
src/signals/signals.c


OBJ = $(SRC:.c=.o)

all: $(NAME)

$(LIBFT):
	make -C libft

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(OBJ) $(LIBFT) -lreadline -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re