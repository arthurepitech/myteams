##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME    =   myteams_cli

CC      =   gcc
RM      =   rm -f

SRCS 	= 	src/main.c						\
			src/initialize_client.c			\
			src/setup_connection.c			\
			src/main_loop.c					\
			src/command_handler.c			\
			src/cleanup_client.c			\
			src/send_to_server.c			\
			src/receive_from_server.c		\
			src/handler/handle_login.c		\
			src/handler/handle_logout.c		\

OBJS    =   $(SRCS:.c=.o)

CFLAGS  =   -I./include -W -Wall -Wextra -I../libs/myteams -luuid
LDFLAGS =   -L../libs/myteams -lmyteams -Wl,-rpath,./libs/myteams

all:    $(NAME)

$(NAME):	$(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS) $(CFLAGS)

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY: all clean fclean re

