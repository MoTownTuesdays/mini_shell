# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/25 18:28:42 by kisjulia          #+#    #+#              #
#    Updated: 2026/05/17 16:24:29 by mhamedin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= minishell
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g
RM			= rm -f
MAKEFLAGS	+= --no-print-directory

# folder where all .o files will be stored
OBJ_DIR		= obj

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

# include your parsing matrix variable
include parsing_matrix.mk

# pass the matrix through -D
CFLAGS		+= -DPARSING_MATRIX='$(PARSING_MATRIX)'

UNAME_S := $(shell uname -s)

READLINE_INC =
READLINE_LIB = -lreadline

ifeq ($(UNAME_S),Darwin)
	READLINE_PREFIX := $(shell brew --prefix readline 2>/dev/null)
	READLINE_INC = -I$(READLINE_PREFIX)/include
	READLINE_LIB = -L$(READLINE_PREFIX)/lib -lreadline
endif

INCLUDES	= -Iinclude -I$(LIBFT_DIR) $(READLINE_INC)
LDFLAGS		= $(READLINE_LIB)

SUPPRESS_READLINE	= readline.supp
SUPPRESS_COREUTILS	= coreutils.supp

VALGRIND	= valgrind -s \
					--leak-check=full \
					--show-leak-kinds=all \
					--track-origins=yes \
					--track-fds=yes \
					--trace-children=yes \
					--trace-children-skip=/bin/*,/usr/bin/* \
					--suppressions=$(SUPPRESS_READLINE) \
					--suppressions=$(SUPPRESS_COREUTILS)


GREEN		= \033[0;32m
YELLOW		= \033[0;33m
BLUE		= \033[0;34m
RED			= \033[0;31m
RESET		= \033[0m


SRC			=	src/builtins/export_utils_2.c \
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
				src/exec/exec_assign_utils.c \
				src/exec/exec_builtin.c \
				src/exec/exec_builtin_utils.c \
				src/exec/exec_env_utils.c \
				src/exec/exec_binary.c \
				src/exec/exec_cmd.c \
				src/exec/exec_cmd_utils.c \
				src/exec/exec_pipe_utils.c \
				src/exec/exec_pipeline.c \
				src/exec/exec_subshell.c \
				src/exec/exec_main.c \
				src/exec/redir_utils.c \
				src/expand/expand_cmd.c \
				src/expand/expand_parameter_util.c \
				src/expand/expand_parameter.c \
				src/expand/expand_mixed_quotes.c \
				src/expand/expand_mixed_quotes_str.c \
				src/expand/expand_quoted.c \
				src/expand/expand_redir.c \
				src/expand/expand_word_arr.c \
				src/expand/expand.c \
				src/expand/expand_glob.c \
				src/expand/expand_glob_utils.c \
				src/expand/expand_utils.c \
				src/garbage_collector/gc_memory.c \
				src/garbage_collector/gc_split.c \
				src/garbage_collector/gc_array.c \
				src/garbage_collector/gc_str_utils.c \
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
				src/parser/parser_debug.c \
				src/signals/signals.c \
				src/signals/heredoc_signals.c \
				src/heredoc/handle_heredoc.c \
				src/heredoc/heredoc_utils.c \
				src/heredoc/heredoc_cleanup.c

# convert src/file.c -> obj/src/file.o
OBJ			= $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC))

all: $(NAME)

$(LIBFT):
	@echo "$(BLUE)Building libft...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling minishell function: $<$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(LIBFT) $(OBJ)
	@echo "$(GREEN)Linking $(NAME)...$(RESET)"
#	@$(CC) $(OBJ) $(LIBFT) -lreadline -o $(NAME)
	@$(CC) $(OBJ) $(LIBFT) $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)$(NAME) ready.$(RESET)"

clean:
	@echo "$(RED)Cleaning minishell objects...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@echo "$(RED)Cleaning libft objects...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	@echo "$(RED)Removing $(NAME)...$(RESET)"
	@$(RM) $(NAME)
	@echo "$(RED)Removing libft binary...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR) fclean

valgrind: $(NAME)
	$(VALGRIND) ./$(NAME)

valgrind-child: $(NAME)
	$(VALGRIND_CHILD) ./$(NAME)

re: fclean all

.PHONY: all clean fclean re valgrind
