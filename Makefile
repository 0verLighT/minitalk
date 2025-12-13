CC=cc
CCFLAGS= -Wall -Wextra -Werror -g
BUILD_DIR=build
NAME_SERVER = server
NAME_CLIENT = client
CLIENT_DIR=src/client/
SERVER_DIR=src/server/
INCLUDE= -Iincludes

CLIENT_FILES = \
	main.c

SERVER_FILES = \
	main.c
CLIENT_SRC = $(addprefix $(CLIENT_DIR), $(CLIENT_FILES))
SERVER_SRC = $(addprefix $(SERVER_DIR), $(SERVER_FILES))
CLIENT_OBJ = $(patsubst $(CLIENT_DIR)%.c, $(BUILD_DIR)/client/%.o, $(CLIENT_SRC))
SERVER_OBJ = $(patsubst $(SERVER_DIR)%.c, $(BUILD_DIR)/server/%.o, $(SERVER_SRC))


CLIENT_OBJ_DIR = $(BUILD_DIR)/client
SERVER_OBJ_DIR = $(BUILD_DIR)/server
OBJ_DIRS = $(CLIENT_OBJ_DIR) $(SERVER_OBJ_DIR)

all: $(NAME_CLIENT) $(NAME_SERVER)

$(OBJ_DIRS):
	mkdir -p $@

$(NAME_SERVER): $(SERVER_OBJ)
	$(CC) $(CCFLAGS) $(SERVER_OBJ) -o $@

$(NAME_CLIENT): $(CLIENT_OBJ)
	$(CC) $(CCFLAGS) $(CLIENT_OBJ) -o $@

$(BUILD_DIR)/client/%.o: $(CLIENT_DIR)%.c | $(CLIENT_OBJ_DIR)
	$(CC) $(CCFLAGS) -c $< -o $@

$(BUILD_DIR)/server/%.o: $(SERVER_DIR)%.c | $(SERVER_OBJ_DIR)
	$(CC) $(CCFLAGS) -c $< -o $@
clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME_CLIENT) $(NAME_SERVER)

re: fclean all

bonus:

.PHONY: all, re, clean, fclean, bonus
