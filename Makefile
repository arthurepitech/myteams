##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

all:
	make -C server
	make -C client

server:
	make -C server

client:
	make -C client

clean:
	make clean -C server
	make clean -C client
	rm -f myteams_server myteams_cli

fclean: clean
	rm -f myteams_server myteams_cli

re: fclean all

.PHONY: all server client clean fclean re
