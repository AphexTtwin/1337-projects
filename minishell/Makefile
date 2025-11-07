# **************************************************************************** #
NAME    := minishell
CC      := cc
CFLAGS  := -Wall -Wextra -Werror
INCLUDES := -Iincludes -Ilibs/libft

LIBFT_DIR := libs/libft
LIBFT_A   := $(LIBFT_DIR)/libft.a

SRCS = src/big_main.c \
       src/env/env.c \
       src/builtins/echo.c \
       src/builtins/pwd.c \
       src/builtins/env_builtin.c \
       src/builtins/export.c \
       src/builtins/unset.c \
       src/builtins/cd.c \
       src/exec/heredoc.c \
       src/exec/exec_helper.c \
       src/exec/pipeline_run.c \
       src/exec/pipeline_cleanup.c \
       src/exec/pipeline_env.c \
       src/exec/piplen_fds.c \
       src/exec/redirection.c \
       src/exec/redirection2.c \
       src/utils2/errors.c \
       src/utils2/fd.c \
       src/utils2/free_split.c \
	src/cleanup/freedom1.c \
       src/parser/parser_utils.c \
       src/parser/parser.c \
       src/parser/parser1.c \
       src/parser/parser2.c \
       src/parser/parser3.c \
       src/parser/parser4.c \
       src/parser/redir_utils.c \
       src/parser/syntax.c \
       src/parser/syntax1.c \
       src/parser/tokenz.c \
       src/parser/tokenz1.c \
       src/parser/utiles.c \
       src/parser/utiles1.c \
       src/parser/utiles2.c \
       src/gc/gc_init.c \
       src/gc/gc_add.c \
       src/gc/gc_alloc.c \
       src/gc/gc_free.c \
       src/gc/gc_split.c \
       src/gc/gc_strjoin.c \
       src/gc/gc_substr.c \
       src/signals/signal_handler.c \
       src/signals/signal_state.c \
       src/builtins/exit_bultin.c \




OBJS = $(SRCS:.c=.o)

# **************************************************************************** #
all: $(LIBFT_A) $(NAME)
$(LIBFT_A):
	@make -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT_A)
	$(CC) $(CFLAGS) $(INCLUDES) -o $(NAME)  $(OBJS) $(LIBFT_A) -lreadline

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@make -C $(LIBFT_DIR) clean

fclean: clean
	@rm -f $(NAME)
	@make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
# **************************************************************************** #