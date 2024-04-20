##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

all:
	make -C server
	mv server/myteams_server .

server:
	make -C server
	mv server/myteams_server .

clean:
	make clean -C server

fclean:
	make fclean -C server
	rm -f myteams_server

re: fclean all

.PHONY: all clean fclean re
