# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/18 14:33:47 by nkieffer          #+#    #+#              #
#    Updated: 2026/12/22 12:55:24 by bfaechti         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME = lem-in

CC = cc
CFLAGS = -Wall -Wextra -Werror -g3

SRCS = main.c \
       Parsing/parse.c \
       Parsing/room.c \
       Parsing/corridor.c \
       Parsing/free.c \
       Visual/visual.c \
       Visual/visual_utils.c \
       Visual/visual_draw.c

OBJ_DIR = objs
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) libft.a -o $(NAME)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
