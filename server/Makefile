##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME	=	myteams_server

CC		=	gcc
RM		=	rm -f

SRCS	=	src/main.c 								\
			src/my_server_loop.c 					\
			src/update_max_fd.c 					\
			src/accept_new_client.c 				\
			src/handle_client_activity.c			\
			src/my_intlen.c 						\
			src/init/init_server.c 					\
			src/init/init_clients_structures.c 		\
			src/init/init_teams_structures.c 		\
			src/close/close_server.c 				\
			src/close/close_users.c 				\
			src/close/close_users_channels.c 		\

OBJS	=	$(SRCS:.c=.o)

CFLAGS	=	-I./include -W -Wall -Wextra -Werror -luuid

all:	$(NAME)

$(NAME):	$(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(CFLAGS)

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
