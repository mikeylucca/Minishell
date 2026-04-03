/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   other.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 10:53:39 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 10:54:24 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#ifndef UTILS_H
#define UTILS_H


# include "../lib/libft/include/libft.h"
# include <regex.h>
# include <stdio.h>
# include <stdlib.h>
# include <errno.h>
# include <signal.h>
# include <string.h>
# include <limits.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <termios.h>
# include <stdbool.h>
# include <readline/history.h>
# include <readline/readline.h>

// EXIT STATUS
# define SUCCESS 0

# define READLINE_MSG   "\033[1;36m>>>\033[34m \033[0m"
# define HEREDOC_MSG   "\033[1;36m>>\033[34m \033[0m"

# define PERMISSIONS 0644

#endif