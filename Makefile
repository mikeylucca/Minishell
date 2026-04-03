# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#              #
#    Updated: 2025/08/10 20:10:00 by lualbuqu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#=============================== PROJECT CONFIG ===============================

NAME            = minishell

CC              = cc
CFLAGS          = -Wall -Wextra -Werror -g
RM              = rm -rf

#================================ DIRECTORIES ==================================

SRC_DIR         = src/
OBJ_DIR         = obj/
INC_DIR         = include/
LIB_DIR         = lib/

# Library directories
LIBFT_DIR       = $(LIB_DIR)libft/
PRINTF_DIR      = $(LIB_DIR)ft_printf/
GNL_DIR         = $(LIB_DIR)get_next_line/

# Library files
LIBFT           = $(LIBFT_DIR)libft.a
PRINTF_LIB      = $(PRINTF_DIR)libftprintf.a
GNL_LIB         = $(GNL_DIR)libgnl.a

#================================== INCLUDES ===================================

INCLUDES        = -I$(INC_DIR) \
				  -I$(LIBFT_DIR)include \
				  -I$(PRINTF_DIR)include \
				  -I$(GNL_DIR)include

# Readline includes (Linux - uncomment for macOS Homebrew)
INCLUDES        += -I/opt/homebrew/opt/readline/include

#================================== SOURCES ====================================

# Get all .c files recursively from src/ and its subdirectories
SOURCES         = $(shell find $(SRC_DIR) -name "*.c")

# Convert to object files in obj/ directory
OBJECTS         = $(SOURCES:$(SRC_DIR)%.c=$(OBJ_DIR)%.o)

#================================== LINKING ====================================

# Library linking
LIBS            = -L$(GNL_DIR) -lgnl \
				  -L$(PRINTF_DIR) -lftprintf \
				  -L$(LIBFT_DIR) -lft

# Readline linking (Linux standard, macOS Homebrew below)
#LIBS            += -lreadline
LIBS            += -L/opt/homebrew/opt/readline/lib -lreadline

#=========================== LOADING BAR FUNCTION ===============================
define progress_bar
	for i in `seq 1 80`; do \
		printf "\033[1;36m=\033[0m"; \
		sleep 0.005; \
	done; \
	printf " DONE\n"
endef

#=================================== RULES =====================================

all: libs $(NAME)

# Build all libraries
libs:
	@printf "🛠️ \033[1;35m[BUILD]\033[0m Building libft...\n"
	@$(call progress_bar)
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory --silent 2>/dev/null
	@printf "✅ \033[1;32m[DONE]\033[0m  libft compilation completed\n"
	@printf "🛠️ \033[1;35m[BUILD]\033[0m Building ft_printf...\n"
	@$(call progress_bar)
	@$(MAKE) -C $(PRINTF_DIR) --no-print-directory --silent 2>/dev/null
	@printf "✅ \033[1;32m[DONE]\033[0m  ft_printf compilation completed\n"
	@printf "🛠️ \033[1;35m[BUILD]\033[0m Building get_next_line...\n"
	@$(call progress_bar)
	@$(MAKE) -C $(GNL_DIR) --no-print-directory --silent 2>/dev/null
	@printf "✅ \033[1;32m[DONE]\033[0m  get_next_line compilation completed\n"

obj_build_prep:
	@printf "🛠️ \033[1;35m[BUILD]\033[0m Building minishell objects...\n"
	@$(call progress_bar)

# Just a dependency trick so the progress bar appears once for object compilation
$(OBJECTS): | obj_build_prep

# Build main executable
$(NAME): $(OBJECTS) $(LIBFT) $(PRINTF_LIB) $(GNL_LIB)
	@printf "🛠️ \033[1;35m[BUILD]\033[0m Linking $(NAME)...\n"
	@$(call progress_bar)
	@$(CC) $(CFLAGS) $(OBJECTS) $(LIBS) -o $(NAME)
	@printf "✅ \033[1;32m[DONE]\033[0m  $(NAME) created successfully!\n"

# Compile source files to object files (silent)
$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Ensure libraries exist
$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory --silent 2>/dev/null

$(PRINTF_LIB):
	@$(MAKE) -C $(PRINTF_DIR) --no-print-directory --silent 2>/dev/null

$(GNL_LIB):
	@$(MAKE) -C $(GNL_DIR) --no-print-directory --silent 2>/dev/null

#================================ UTILITY RULES ================================

run: all
	@printf "🚀 \033[1;32mRunning $(NAME)...\033[0m\n"
	@./$(NAME)

# Debug with valgrind
debug: all
	@printf "🐛 \033[1;33mRunning with valgrind...\033[0m\n"
	@valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all ./$(NAME)

# Debug with readline leak suppression
debug_suppress: all
	@printf "🐛 \033[1;33mRunning with valgrind (readline leaks suppressed)...\033[0m\n"
	@valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all \
		--suppressions=valg.supp ./$(NAME)

# Full valgrind check
vfull: all
	@printf "🔍 \033[1;33mFull valgrind check...\033[0m\n"
	@valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all \
		--track-fds=yes --trace-children=yes -s ./$(NAME)

# Full valgrind check with readline leak suppression
vfull_suppress: all
	@printf "🔍 \033[1;33mFull valgrind check (readline leaks suppressed)...\033[0m\n"
	@valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all \
		--track-fds=yes --trace-children=yes --suppressions=valg.supp -s ./$(NAME)

#================================ CLEAN RULES ==================================

clean:
	@$(RM) $(OBJ_DIR)
	@printf "🧹 \033[1;36m[CLEAN]\033[0m minishell object files cleaned\n"
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m libft object files cleaned\n"
	@$(MAKE) -C $(PRINTF_DIR) clean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m ft_printf object files cleaned\n"
	@$(MAKE) -C $(GNL_DIR) clean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m get_next_line object files cleaned\n"

fclean: clean
	@$(RM) $(NAME)
	@printf "🧹 \033[1;36m[CLEAN]\033[0m minishell executable removed\n"
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m libft.a removed\n"
	@$(MAKE) -C $(PRINTF_DIR) fclean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m libftprintf.a removed\n"
	@$(MAKE) -C $(GNL_DIR) fclean --no-print-directory --silent 2>/dev/null
	@printf "🧹 \033[1;36m[CLEAN]\033[0m libgnl.a removed\n"
	@printf "🗑️ \033[1;36m[FCLEAN]\033[0m All files cleaned\n"

re: fclean all

#================================= TEST RULES ==================================

test: all
	@printf "🧪 \033[1;36mRunning tests...\033[0m\n"
	@bash tests/run_tests.sh

norm:
	@printf "📏 \033[1;36mChecking norminette...\033[0m\n"
	@norminette $(SRC_DIR) $(INC_DIR) $(LIBFT_DIR)src $(LIBFT_DIR)include

#================================= HELP RULE ===================================

help:
	@printf "\033[1;36mAvailable targets:\033[0m\n"
	@printf "  \033[1;32mall\033[0m     - Build everything\n"
	@printf "  \033[1;32mlibs\033[0m    - Build only libraries\n"
	@printf "  \033[1;32mrun\033[0m     - Build and run $(NAME)\n"
	@printf "  \033[1;32mdebug\033[0m   - Run with valgrind\n"
	@printf "  \033[1;32mdebug_suppress\033[0m - Run with valgrind (readline leaks suppressed)\n"
	@printf "  \033[1;32mvfull\033[0m   - Full valgrind check\n"
	@printf "  \033[1;32mvfull_suppress\033[0m - Full valgrind check (readline leaks suppressed)\n"
	@printf "  \033[1;32mtest\033[0m    - Run tests\n"
	@printf "  \033[1;32mnorm\033[0m    - Check norminette\n"
	@printf "  \033[1;32mclean\033[0m   - Remove object files\n"
	@printf "  \033[1;32mfclean\033[0m  - Remove all generated files\n"
	@printf "  \033[1;32mre\033[0m      - Rebuild everything\n"
	@printf "  \033[1;32mhelp\033[0m    - Show this help\n"

#================================= PHONY TARGETS ===============================

.PHONY: all libs clean fclean re run debug debug_suppress vfull vfull_suppress test norm help