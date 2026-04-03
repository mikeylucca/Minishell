# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/15 17:54:25 by lualbuqu          #+#    #+#              #
#    Updated: 2025/02/13 18:32:54 by lualbuqu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#=============================== DIRECTORIES ===================================
SRC_DIR             = src/
OBJ_DIR             = obj/

LIBFT_DIR           = libft/src
GNL_DIR             = gnl/src
PRINTF_DIR          = ft_printf/src
EXTRAS_DIR					=	$(LIBFT_DIR)extras/

#======================== COMPILATION & CONSTANTS ==============================
CC                  = cc
AR									= ar rcs
FLAGS               = -Wall -Wextra -Werror

RM                  = rm -rf

SRCS                = $(LIBFT_SRCS) $(GNL_SRCS) $(PRINTF_SRCS) $(EXTRAS_SRCS)
OBJS                = $(patsubst %.c,$(OBJ_DIR)%.o,$(SRCS))

NAME                = libft.a

#=============================== SOURCES =======================================
LIBFT_SRCS          = $(LIBFT_DIR)ft_isalpha.c \
                      $(LIBFT_DIR)ft_isdigit.c \
                      $(LIBFT_DIR)ft_isalnum.c \
                      $(LIBFT_DIR)ft_isascii.c \
                      $(LIBFT_DIR)ft_isprint.c \
                      $(LIBFT_DIR)ft_strlen.c \
                      $(LIBFT_DIR)ft_memset.c \
                      $(LIBFT_DIR)ft_bzero.c \
                      $(LIBFT_DIR)ft_memcpy.c \
                      $(LIBFT_DIR)ft_memmove.c \
                      $(LIBFT_DIR)ft_strlcpy.c \
                      $(LIBFT_DIR)ft_strlcat.c \
                      $(LIBFT_DIR)ft_toupper.c \
                      $(LIBFT_DIR)ft_tolower.c \
                      $(LIBFT_DIR)ft_strchr.c \
                      $(LIBFT_DIR)ft_strrchr.c \
                      $(LIBFT_DIR)ft_strncmp.c \
                      $(LIBFT_DIR)ft_memchr.c \
                      $(LIBFT_DIR)ft_memcmp.c \
                      $(LIBFT_DIR)ft_strnstr.c \
                      $(LIBFT_DIR)ft_atoi.c \
                      $(LIBFT_DIR)ft_strdup.c \
                      $(LIBFT_DIR)ft_calloc.c \
                      $(LIBFT_DIR)ft_putnbr_fd.c \
                      $(LIBFT_DIR)ft_putchar_fd.c \
                      $(LIBFT_DIR)ft_putstr_fd.c \
                      $(LIBFT_DIR)ft_strjoin.c \
                      $(LIBFT_DIR)ft_split.c \
                      $(LIBFT_DIR)ft_substr.c \
                      $(LIBFT_DIR)ft_itoa.c

EXTRAS_SRCS         = $(EXTRAS_DIR)ft_strcmp.c \
                      $(EXTRAS_DIR)ft_strspn.c \
                      $(EXTRAS_DIR)ft_strcspn.c \
                      $(EXTRAS_DIR)join_free.c \
                      $(EXTRAS_DIR)ft_split2.c \
                      $(EXTRAS_DIR)ft_substr2.c \
                      $(EXTRAS_DIR)ft_free_array.c \
                      $(EXTRAS_DIR)ft_arraylen.c \
                      $(EXTRAS_DIR)ft_power.c \
                      $(EXTRAS_DIR)ft_div_mod.c \
                      $(EXTRAS_DIR)ft_substr_range.c \
                      $(EXTRAS_DIR)ft_strndup.c \
                      $(EXTRAS_DIR)ft_charpos.c \
                      $(EXTRAS_DIR)ft_arrayjoin.c \
                      $(EXTRAS_DIR)ft_arrayjoin2.c \
                      $(EXTRAS_DIR)ft_split3.c \
                      $(EXTRAS_DIR)ft_isspace.c

GNL_SRCS            = $(GNL_DIR)get_next_line.c \
                      $(GNL_DIR)get_next_line_utils.c

PRINTF_SRCS         = $(PRINTF_DIR)ft_printf.c \
                      $(PRINTF_DIR)ft_printf_utils.c \
                      $(PRINTF_DIR)ft_printf_utils2.c \
                      $(PRINTF_DIR)ft_printf_utils3.c \
                      $(PRINTF_DIR)ft_fdprintf.c \
                      $(PRINTF_DIR)ft_fdprintf_utils.c 

#==================================== LOGS =====================================

LOG_DIR             = logs/
LOG_FILE            = $(LOG_DIR)build.log # Build log path
ERROR_LOG_FILE      = $(LOG_DIR)error.log # Error log path

#=================================== COLORS ====================================
RESET               = \033[0m
# Regular colors
BLACK               = \033[0;30m
RED                 = \033[0;31m
GREEN               = \033[0;32m
YELLOW              = \033[0;33m
BLUE                = \033[0;34m
MAGENTA             = \033[0;35m
CYAN                = \033[0;36m
WHITE               = \033[0;37m

# Bold colors
BOLD_BLACK          = \033[1;30m
BOLD_RED            = \033[1;31m
BOLD_GREEN          = \033[1;32m
BOLD_YELLOW         = \033[1;33m
BOLD_BLUE           = \033[1;34m
BOLD_MAGENTA        = \033[1;35m
BOLD_CYAN           = \033[1;36m
BOLD_WHITE          = \033[1;37m

#=============================== MESSAGES & LOGS ===============================
LIBFT_MSG						= @echo "✅$(GREEN)[DONE]$(RESET) LIBFT BUILT SUCCESSFULLY!\n"

#==================================== RULES ====================================
all: create_logs $(NAME)

create_logs: 
	@mkdir -p $(LOG_DIR)
	@touch $(LOG_FILE)
	@touch $(ERROR_LOG_FILE)

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)
	@echo "✅ Created $< successfully!\n" >> $(LOG_FILE)
	@$(LIBFT_MSG)

$(OBJ_DIR)%.o: %.c
	@mkdir -p $(@D)
	@{ \
		tmp_err_log=$$(mktemp); \
		if $(CC) $(FLAGS) -c $< -o $@ >> $(LOG_FILE) 2> "$$tmp_err_log"; then \
			echo "✅$(BOLD_GREEN)[SUCCESS]$(RESET) $< compiled successfully!" >> $(LOG_FILE); \
		else \
			echo "❌$(BOLD_RED)[ERROR]$(RESET) Error while compiling $<. See $(ERROR_LOG_FILE)." >> $(LOG_FILE); \
			cat "$$tmp_err_log" >> $(ERROR_LOG_FILE); \
			cat "$$tmp_err_log"; \
			rm -f "$$tmp_err_log"; \
			exit 1; \
		fi; \
		cat "$$tmp_err_log" >> $(ERROR_LOG_FILE); \
		rm -f "$$tmp_err_log"; \
	}

clean: 
	@$(RM) $(OBJ_DIR)

lclean: 
	@$(RM) $(LOG_DIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

.PHONY: all create_logs clean fclean lclean re