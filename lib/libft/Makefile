# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#              #
#    Updated: 2025/10/21 16:34:57 by lualbuqu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#========================== PROJECT CONFIGURATION ==========================
NAME = libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
AR = ar rcs
RM = rm -f

#============================== DIRECTORIES ===============================
SRC_DIR = src/
OBJ_DIR = obj/
INC_DIR = include/
EXTRAS_DIR = $(SRC_DIR)extras/

#================================= INCLUDES =================================
INCLUDES = -I$(INC_DIR)

#================================== SOURCES =================================

# Core libft functions
LIBFT_SRCS = ft_atoi.c ft_atol.c ft_bzero.c ft_calloc.c \
			 ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c \
			 ft_itoa.c ft_memchr.c ft_memcmp.c ft_memcpy.c ft_memmove.c \
			 ft_memset.c ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c \
			 ft_putstr_fd.c ft_split.c ft_strchr.c ft_strdup.c \
			 ft_striteri.c ft_strjoin.c ft_strlcat.c ft_strlcpy.c \
			 ft_strlen.c ft_strmapi.c ft_strncmp.c ft_strnstr.c \
			 ft_strrchr.c ft_strtrim.c ft_substr.c ft_tolower.c ft_toupper.c

# Linked list functions
LST_SRCS = ft_lstadd_back.c ft_lstadd_front.c ft_lstclear.c \
		   ft_lstdelone.c ft_lstiter.c ft_lstlast.c ft_lstmap.c \
		   ft_lstnew.c ft_lstsize.c

# Extra utility functions
EXTRA_SRCS = calloc_exit.c error_status.c recursive_power.c \
			 ft_puthexadecimal.c ft_putpointer.c ft_putunsigned.c

# Functions in extras directory
EXTRAS_FUNCS = join_free.c join_free_choose.c ft_strspn.c ft_substr2.c ft_substr_range.c \
			   ft_strcspn.c ft_strndup.c ft_split2.c ft_split3.c \
			   ft_strcmp.c ft_div_mod.c ft_free_array.c ft_isspace.c \
			   ft_power.c ft_arraylen.c ft_charpos.c ft_arrayjoin.c ft_arrayjoin2.c \
			   ft_arraydup.c ft_free_str_array.c

# Combine all sources with proper paths
ALL_SRCS = $(LIBFT_SRCS) $(LST_SRCS) $(EXTRA_SRCS)
EXTRAS_SRCS = $(EXTRAS_FUNCS)

# Generate object files
OBJS = $(addprefix $(OBJ_DIR), $(ALL_SRCS:.c=.o)) \
	   $(addprefix $(OBJ_DIR)extras/, $(EXTRAS_SRCS:.c=.o))

#================================== RULES ===================================

all: $(NAME)

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)

# Create object files from source files (silent)
$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Create object files from extras directory (silent)
$(OBJ_DIR)extras/%.o: $(EXTRAS_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJ_DIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

# Phony targets
.PHONY: all clean fclean re

# Help target
help:
	@printf "Available targets:\n"
	@printf "  all     - Build libft.a\n"
	@printf "  clean   - Remove object files\n"
	@printf "  fclean  - Remove object files and libft.a\n"
	@printf "  re      - Rebuild everything\n"
	@printf "  help    - Show this help message\n" 