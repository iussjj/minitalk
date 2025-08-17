# Compiler
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Libft
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Executable names
SERVER = server
CLIENT = client

# Sources and objects for server/client
SERVER_SRC = server.c
SERVER_OBJ = $(SERVER_SRC:.c=.o)

CLIENT_SRC = client.c client_utils.c
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)

# Default target
all: $(LIBFT) $(SERVER) $(CLIENT)

# Build server and client, linking against libft
$(SERVER): $(SERVER_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(SERVER_OBJ) -L$(LIBFT_DIR) -lft -o $(SERVER)

$(CLIENT): $(CLIENT_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(CLIENT_OBJ) -L$(LIBFT_DIR) -lft -o $(CLIENT)

# Compile .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build libft first (calls libft's own Makefile)
$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

# Clean only this directory's .o
clean:
	rm -f $(SERVER_OBJ) $(CLIENT_OBJ)
	$(MAKE) -C $(LIBFT_DIR) clean

# Remove everything, including binaries and library
fclean: clean
	rm -f $(SERVER) $(CLIENT)
	$(MAKE) -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re