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
			src/convert_string_to_time.c	\
			src/send_formatted_output.c		\
			src/handler/handle_login.c		\
			src/handler/handle_logout.c		\
			src/handler/handle_users.c		\
			src/handler/handle_user.c		\
			src/handler/handle_send.c		\
			src/handler/handle_messages.c	\
			src/handler/handle_subscribe.c	\
			src/handler/handle_subscribed.c	\
			src/handler/handle_unsubscribe.c\
			src/handler/handle_use.c		\
			src/handler/handle_create.c		\
			src/handler/handle_list.c		\
			src/handler/handle_info.c		\
			src/handler/handle_help.c		\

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
