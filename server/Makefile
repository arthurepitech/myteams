##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME	=	myteams_server

CC		=	gcc
RM		=	rm -f

SRCS	=	src/main.c 						\
			src/my_server_loop.c 			\
			src/update_max_fd.c 			\
			src/init_server.c 				\
			src/accept_new_client.c 		\
			src/handle_client_activity.c	\
			src/close_server.c				\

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
