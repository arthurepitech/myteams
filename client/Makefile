##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME	=	myteams_cli

CC		=	gcc
RM		=	rm -f

SRCS	=	src/main.c 						\

OBJS	=	$(SRCS:.c=.o)

CFLAGS	=	-I./include -W -Wall -Wextra -Werror

all:	$(NAME)

$(NAME):	$(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(CFLAGS)

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
