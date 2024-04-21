##
## EPITECH PROJECT, 2024
## myteams
## File description:
## Makefile
##

NAME    =   myteams_server

CC      =   gcc
RM      =   rm -f

SRCS    =   src/main.c                          \
            src/my_server_loop.c                \
            src/update_max_fd.c                 \
            src/accept_new_client.c             \
            src/handle_client_activity.c        \
            src/dispatch_command.c              \
            src/init_server.c                   \
            src/close/close_server.c            \
            src/close/close_user.c              \
            src/generate_uuid.c                 \
            src/my_str_to_word_array.c          \
            src/split_input.c                   \
            src/send_formatted_output.c         \
            src/convert_time_to_string.c        \
            src/check_existing_component.c      \
            src/user/update_use_team.c          \
            src/user/user_private_message.c     \
            src/user/remove_user_from_list.c    \
            src/user/subscription_managment.c   \
            src/handler/handle_help.c           \
            src/handler/handle_login.c          \
            src/handler/handle_logout.c         \
            src/handler/handle_users.c          \
            src/handler/handle_user.c           \
            src/handler/handle_send.c           \
            src/handler/handle_messages.c       \
            src/handler/handle_subscribe.c      \
            src/handler/handle_subscribed.c     \
            src/handler/handle_unsubscribe.c    \
            src/handler/handle_use.c            \
            src/handler/handle_create.c         \
            src/handler/handle_list.c           \
            src/handler/handle_info.c           \
            src/find/find_channel_by_uuid.c     \
            src/find/find_team_by_uuid.c        \
            src/find/find_thread_by_uuid.c      \
            src/find/find_user_by_uuid.c        \
            src/find/find_message_by_uuid.c     \

OBJS    =   $(SRCS:.c=.o)

all:    $(NAME)

$(NAME):	$(OBJS)
	$(CC) -o $(NAME) $(OBJS)                                    \
        -L../libs/myteams -lmyteams -Wl,-rpath,./libs/myteams   \
        -I./include -W -Wall -Wextra -I../libs/myteams -luuid

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY: all clean fclean re
