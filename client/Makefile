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

OBJS    =   $(SRCS:.c=.o)

CFLAGS  =   -I./include -W -Wall -Wextra -I../libs/myteams -luuid
LDFLAGS =   -L../libs/myteams -lmyteams -Wl,-rpath,..//libs/myteams

all:    $(NAME)

$(NAME):	$(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS) $(CFLAGS)

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY: all clean fclean re

