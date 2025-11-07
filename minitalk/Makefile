# Compiler Settings
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

# Directories
MANDATORY_DIR = mandatory
BONUS_DIR = bonus

# Files
MANDATORY_SRC = $(MANDATORY_DIR)/server.c $(MANDATORY_DIR)/client.c $(MANDATORY_DIR)/ft_printf.c
BONUS_SRC = $(BONUS_DIR)/server_bonus.c $(BONUS_DIR)/client_bonus.c $(BONUS_DIR)/ft_printf_bonus.c

# automatic substitution
MANDATORY_OBJ = $(MANDATORY_SRC:.c=.o)
BONUS_OBJ = $(BONUS_SRC:.c=.o)

# Executables
SERVER = server
CLIENT = client
SERVER_BONUS = server_bonus
CLIENT_BONUS = client_bonus

# Build Rules
all: $(SERVER) $(CLIENT)

$(SERVER): $(MANDATORY_DIR)/server.o $(MANDATORY_DIR)/ft_printf.o
	$(CC) $(CFLAGS) $^ -o $@

$(CLIENT): $(MANDATORY_DIR)/client.o $(MANDATORY_DIR)/ft_printf.o
	$(CC) $(CFLAGS) $^ -o $@

bonus: $(SERVER_BONUS) $(CLIENT_BONUS)

$(SERVER_BONUS): $(BONUS_DIR)/server_bonus.o $(BONUS_DIR)/ft_printf_bonus.o
	$(CC) $(CFLAGS) $^ -o $@

$(CLIENT_BONUS): $(BONUS_DIR)/client_bonus.o $(BONUS_DIR)/ft_printf_bonus.o
	$(CC) $(CFLAGS) $^ -o $@

# Cleaning Rules
clean:
	$(RM) $(MANDATORY_OBJ) $(BONUS_OBJ)

fclean: clean
	$(RM) $(SERVER) $(CLIENT) $(SERVER_BONUS) $(CLIENT_BONUS)

re: fclean all

.PHONY: all bonus clean fclean re