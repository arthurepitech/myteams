##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

all:
	make -C server
	make -C client
	cp server/myteams_server .
	cp client/myteams_cli .

clean:
	make clean -C server
	make clean -C client

fclean:
	make fclean -C server
	make fclean -C client
	rm -f myteams_server
	rm -f myteams_cli

re: fclean all

.PHONY: all clean fclean re
