# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefilelexer.mk                                   :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/10 16:42:56 by jkis              #+#    #+#              #
#    Updated: 2026/05/12 19:42:00 by jkis             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = lexer_test

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

# include paths
INCLUDES = -Iinclude -Ilibft

LIBFT = libft/libft.a

SRC = \
src/lexer/lexer_tester.c \
src/lexer/lexer.c \
src/lexer/lexer_utils.c \
src/lexer/operators.c \
src/lexer/input_handling.c \
src/garbage_collector/gc_memory.c \
src/garbage_collector/gc_split.c \
src/garbage_collector/gc_str_utils.c \
src/error/errors.c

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
