CC=cc
CCFLAGS= -Wall -Wextra -Werror -g 
BUILD_DIR=build
NAME_SERVER = server
NAME_SERVER_BONUS = server_bonus
NAME_CLIENT_BONUS = client_bonus
NAME_CLIENT = client
CLIENT_DIR=src/client/
SERVER_DIR=src/server/
CORE_DIR=src/core/
INCLUDE= -Iinclude

CLIENT_FILES = \
	main.c

SERVER_FILES = \
	main.c
CORE_FILES = \
	ft_atoi_base.c \
	ft_strlen.c \
	ft_strdup.c

CLIENT_FILES_BONUS = \
	bonus.c

SERVER_FILES_BONUS = \
	bonus.c

CLIENT_SRC = $(addprefix $(CLIENT_DIR), $(CLIENT_FILES))
CLIENT_SRC_BONUS = $(addprefix $(CLIENT_DIR), $(CLIENT_FILES_BONUS))
CORE_SRC = $(addprefix $(CORE_DIR), $(CORE_FILES))
SERVER_SRC = $(addprefix $(SERVER_DIR), $(SERVER_FILES))
SERVER_SRC_BONUS = $(addprefix $(SERVER_DIR), $(SERVER_FILES_BONUS))
CLIENT_OBJ = $(patsubst $(CLIENT_DIR)%.c, $(BUILD_DIR)/client/%.o, $(CLIENT_SRC))
CORE_OBJ = $(patsubst $(CORE_DIR)%.c, $(BUILD_DIR)/core/%.o, $(CORE_SRC))
SERVER_OBJ = $(patsubst $(SERVER_DIR)%.c, $(BUILD_DIR)/server/%.o, $(SERVER_SRC))
SERVER_OBJ_BONUS = $(patsubst $(SERVER_DIR)%.c, $(BUILD_DIR)/server/%.o, $(SERVER_SRC_BONUS))
CLIENT_OBJ_BONUS = $(patsubst $(CLIENT_DIR)%.c, $(BUILD_DIR)/client/%.o, $(CLIENT_SRC_BONUS))


CLIENT_OBJ_DIR = $(BUILD_DIR)/client
CORE_OBJ_DIR = $(BUILD_DIR)/core
SERVER_OBJ_DIR = $(BUILD_DIR)/server
OBJ_DIRS = $(CLIENT_OBJ_DIR) $(SERVER_OBJ_DIR) $(CORE_OBJ_DIR)

all: $(NAME_CLIENT) $(NAME_SERVER)

$(OBJ_DIRS):
	mkdir -p $@

$(NAME_SERVER): $(SERVER_OBJ) $(CORE_OBJ)
	$(CC) $(CCFLAGS) $(INCLUDE) $(SERVER_OBJ) $(CORE_OBJ) -o $@

$(NAME_CLIENT): $(CLIENT_OBJ) $(CORE_OBJ)
	$(CC) $(CCFLAGS) $(INCLUDE) $(CLIENT_OBJ) $(CORE_OBJ) -o $@

$(BUILD_DIR)/core/%.o: $(CORE_DIR)%.c | $(CORE_OBJ_DIR)
	$(CC) $(CCFLAGS) $(INCLUDE) -c $< -o $@

$(BUILD_DIR)/client/%.o: $(CLIENT_DIR)%.c | $(CLIENT_OBJ_DIR)
	$(CC) $(CCFLAGS) $(INCLUDE) -c $< -o $@

$(BUILD_DIR)/server/%.o: $(SERVER_DIR)%.c | $(SERVER_OBJ_DIR)
	$(CC) $(CCFLAGS) $(INCLUDE) -c $< -o $@

$(NAME_SERVER_BONUS): $(SERVER_OBJ_BONUS) $(CORE_OBJ)
	$(CC) $(CCFLAGS) $(INCLUDE) $(SERVER_OBJ_BONUS) $(CORE_OBJ) -o $@

$(NAME_CLIENT_BONUS): $(CLIENT_OBJ_BONUS) $(CORE_OBJ)
	$(CC) $(CCFLAGS) $(INCLUDE) $(CLIENT_OBJ_BONUS) $(CORE_OBJ) -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME_CLIENT) $(NAME_SERVER) $(NAME_CLIENT_BONUS) $(NAME_SERVER_BONUS)

re: fclean all

bonus: $(NAME_CLIENT_BONUS) $(NAME_SERVER_BONUS)

.PHONY: all, re, clean, fclean, bonus
