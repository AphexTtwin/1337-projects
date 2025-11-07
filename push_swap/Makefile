NAME = push_swap
SRCS = src/main.c \
       src/parse/parsing.c \
	   src/instructions/push.c \
	   src/instructions/reverse_rotate.c \
	   src/instructions/rotate.c \
	   src/instructions/swap.c \
	   src/sort/sort.c \
	   src/sort/utils.c 

OBJS = $(SRCS:.c=.o)
	#    src/sort/old_sort.c 

CFLAGS = -Wall -Wextra -Werror
INC = includes/push_swap.h
LIBFT = libs/libft/libft.a

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	cc $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c $(INC)
	cc $(CFLAGS) -c $< -o $@

$(LIBFT):
	@make -C libs/libft/

clean:
	@make clean -C libs/libft/
	$(RM) $(OBJS)

fclean: clean
	@make fclean -C libs/libft/
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
