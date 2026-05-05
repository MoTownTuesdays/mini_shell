# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kisjulia <kisjulia@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/25 18:28:42 by kisjulia          #+#    #+#              #
#    Updated: 2026/05/05 16:02:44 by kisjulia         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minshell
CC = cc
CFALGS = -Wall -Wextra -Werror -g
RM = rm -f

INCLUDES = -Iinclude -Ilibft
LIBFT = libft/libft.a
SRC = src/builtins/export_utils_2.c \
src/builtins/export_utils.c \
src/builtins/ft_cd.c \
src/builtins/ft_echo \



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