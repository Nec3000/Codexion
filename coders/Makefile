NAME        = codex

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

SRCS		= main.c \
			  init/parse.c \
			  utils/errors.c \
			  utils/utils.c \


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
