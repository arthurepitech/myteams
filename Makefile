##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

CC = gcc
LIBS = -Llibs/myteams -lmyteams

all: server client

server:
	make -C server
	mv server/myteams_server .

client:
	make -C client
	mv client/myteams_client .

lib:
	make -C libs/myteams

clean:
	make clean -C server
	make clean -C client
	rm -f myteams_server myteams_client

fclean: clean
	make fclean -C libs/myteams
	rm -f myteams_server myteams_client

re: fclean all

.PHONY: all server client lib clean fclean re
