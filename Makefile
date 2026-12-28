# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nkieffer <nkieffer@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/18 14:33:47 by nkieffer          #+#    #+#              #
#    Updated: 2026/12/18 15:40:36 by nkieffer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = lem-in
CC = cc
CFLAGS = -Wall -Wextra -Werror -g3
SOURCES = main.c \

OBJS = $(SOURCES:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(OBJS) libft.a -o $(NAME) 


clean :
	rm -rf $(OBJS)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY : all clean fclean re
