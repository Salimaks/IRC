NAME = ircserv
# Directories and Paths
SRC_DIR = ./src
OBJ_DIR = ./obj
INC_DIR = ./include

# Compiler and Flags
CC = c++
CFLAGS = -std=c++98 -Wall -Werror -Wextra -I$(INC_DIR)
RM = rm -f

# Colors
GREEN = \033[1;32m
BEIGE = \033[1;33m
RED = \033[1;31m
BLUE = \033[1;34m
CYAN = \033[1;36m
MAGENTA = \033[1;35m
NC = \033[0m

# Source files
SRC_FILES = $(SRC_DIR)/server_core.cpp $(SRC_DIR)/server_commands.cpp $(SRC_DIR)/server_auth.cpp $(SRC_DIR)/server_network.cpp $(SRC_DIR)/main.cpp $(SRC_DIR)/client.cpp $(SRC_DIR)/channel_core.cpp $(SRC_DIR)/channel_setters.cpp $(SRC_DIR)/channel_getters.cpp $(SRC_DIR)/channel_clients.cpp $(SRC_DIR)/cmd_invite.cpp $(SRC_DIR)/cmd_kick.cpp $(SRC_DIR)/cmd_part.cpp $(SRC_DIR)/cmd_quit.cpp $(SRC_DIR)/cmd_join.cpp $(SRC_DIR)/cmd_mode.cpp $(SRC_DIR)/cmd_topic.cpp $(SRC_DIR)/cmd_privmsg.cpp
HEADER_FILES = $(INC_DIR)/server.hpp $(INC_DIR)/client.hpp $(INC_DIR)/irc.hpp $(INC_DIR)/colors.hpp $(INC_DIR)/channel.hpp $(INC_DIR)/define.hpp

# Object files
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC_FILES))

# Rules
all: $(NAME)

$(NAME): $(OBJ)
	@echo -e "$(MAGENTA)Linking object files into executable...$(NC)"
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME) || { echo -e "$(RED)Compilation failed!$(NC)"; exit 1; }
	@echo -e "$(GREEN)Compilation successful! Executable: $(CYAN)$(NAME)$(NC)"

$(OBJ_DIR):
	@echo -e "$(MAGENTA)Creating $(OBJ_DIR) directory...$(NC)"
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADER_FILES) | $(OBJ_DIR)
	@echo -e "$(BEIGE)Compiling $< into $@$(NC)"
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@ || { echo -e "$(RED)Compilation failed on $<$(NC)"; exit 1; }

clean:
	@if [ -d $(OBJ_DIR) ]; then \
		$(RM) -r $(OBJ_DIR); \
		echo -e "$(BLUE)Object files cleaned!$(NC)"; \
	fi

fclean: clean
	@if [ -f $(NAME) ]; then \
		$(RM) $(NAME); \
		echo -e "$(BLUE)$(NAME) executable files cleaned!$(NC)"; \
	fi

re: fclean all

.PHONY: all clean fclean re
