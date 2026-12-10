NAME        = codexion

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread

SRCS		= main.c \
			  init/parse.c \
			  init/handle_threads.c \
			  simulation/coder.c \
			  simulation/dongle_management.c \
			  simulation/edf_access.c \
			  simulation/fifo_access.c \
			  simulation/monitor.c \
			  simulation/queue_management.c \
			  utils/errors.c \
			  utils/utils.c \
			  utils/printer.c \
			  simulation/queue_utils.c




OBJS        = $(SRCS:.c=.o)

RM          = rm -f

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
