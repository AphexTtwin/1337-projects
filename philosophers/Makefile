NAME	= philo

CC		= cc
CFLAGS	= -Wall -Wextra -Werror

SRCS	= philo.c utils.c thread_creation.c philos_routine.c init_all.c init_philos.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
