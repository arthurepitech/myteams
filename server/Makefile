##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

SRC     =       $(shell find ./ -name '*.c')

FLAGS    =      -Wall -Wextra -I ../include/ -I ../libs/myteams/ \
                -luuid -L ../libs/myteams/ -lmyteams
NAME    =       ../myteams_server

OBJ     =       $(SRC:.c=.o)

OBJ 	= $(SRC:.c=.o)

all:	 $(OBJ)
	gcc -o $(NAME) $(OBJ) $(FLAGS)

%.o: %.c
	gcc $(FLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ)

fclean: clean
	@rm -rf $(NAME)

re:	fclean	all

.PHONY: all clean clean_v fclean re valgrind
