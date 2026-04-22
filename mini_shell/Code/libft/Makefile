# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/17 19:33:52 by mhamedin          #+#    #+#              #
#    Updated: 2026/04/15 21:47:05 by mhamedin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

SRC_NAMES = ft_isalpha ft_isdigit ft_isalnum ft_isascii ft_isprint ft_strlen \
	ft_memset ft_bzero ft_memcpy ft_memmove ft_strlcpy ft_strlcat \
	ft_toupper ft_tolower ft_strchr ft_strrchr ft_strncmp ft_memchr \
	ft_memcmp ft_strnstr ft_atoi ft_calloc ft_strdup \
	ft_lstadd_back ft_lstadd_front ft_lstclear ft_lstdelone ft_lstiter\
	ft_lstlast ft_lstmap ft_lstnew \
	ft_substr ft_strjoin ft_strtrim ft_split ft_itoa ft_strmapi  ft_realloc \
	ft_striteri ft_putchar_fd ft_putstr_fd ft_putendl_fd ft_putnbr_fd get_next_line \
	ft_arrlen ft_arradd ft_arrmerg ft_strcpy ft_strcmp

SRC  = $(addprefix src/,$(addsuffix .c,$(SRC_NAMES)))
OBJ  = $(addprefix obj/,$(addsuffix .o,$(SRC_NAMES)))

INCLUDE = libft.h
CC = cc
RM = rm -rf
CFLAGS = -Wall -Wextra -Werror -I.

# Colors
RESET = \033[0m
BOLD = \033[1m
RED    = \033[31m
GREEN  = \033[32m
YELLOW = \033[33m
BLUE   = \033[34m
CYAN   = \033[36m

all: $(NAME)

$(NAME): $(OBJ)
	@ar rcs $@ $^
	@printf "$(GREEN)$(BOLD)[OK]$(RESET) $(CYAN)%s$(RESET) created successfully\n" "$(NAME)"

obj/%.o: src/%.c $(INCLUDE)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@printf "$(BLUE)[CC]$(RESET) $(YELLOW)%s$(RESET) has been compiled\n" "$(@F:.o=)"

clean:
	@$(RM) obj
	@printf "$(YELLOW)[CLEAN]$(RESET) object directory removed\n"

fclean: clean
	@$(RM) $(NAME)
	@printf "$(RED)[FCLEAN]$(RESET) %s removed\n" "$(NAME)"

re: fclean all

.PHONY: all clean fclean re

