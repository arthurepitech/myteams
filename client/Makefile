##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME    =   myteams_cli

CC      =   gcc
RM      =   rm -f

SRCS    =   src/main.c                          \
			src/command_dispatcher.c			\
			src/utility_functions.c				\
			src/command_handlers.c				\
			src/network_utilities.c				\

SRCBIS 	= 	srcbis/main.c						\
			srcbis/initialize_client.c			\
			srcbis/setup_connection.c			\
			srcbis/main_loop.c					\
			srcbis/command_handler.c			\
			srcbis/cleanup_client.c				\
			srcbis/send_to_server.c				\
			srcbis/receive_from_server.c		\
			srcbis/handler/handle_login.c		\
			srcbis/handler/handle_logout.c		\

OBJS    =   $(SRCBIS:.c=.o)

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

