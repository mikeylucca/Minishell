/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structures.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 10:52:01 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/22 13:46:39 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "minishell.h"
#include "utils.h"

typedef enum e_type
{
	DEFAULT = 1, // Qualquer comando + argumento
	BUILTIN, // Qualquer comando criado por nos
	OPERATORS, // Redirect, Heredoc e Pipe
}	t_type;

typedef struct s_export
{
	char	**label;
	char	**value;
}	t_export;

typedef struct s_child_pid
{
	pid_t				pid;
	struct s_child_pid	*next;
}	t_child_pid;

typedef struct s_shell
{
	char **input;
	t_type *type;
	int *index;
	int    *quoted;
	t_export    *exp;

	t_child_pid *child_pids;
	int child_count;

	int status;
	int exit_status;

	int			redirected;

	int			(*builtin)(struct s_shell *, int idx);
	int			infile;
	int			outfile;
	int			heredoc;
}	t_shell;

typedef struct s_token
{
	char				*content;
	int					quoted;
	struct s_token		*next;
}					t_token;

typedef struct s_lex
{
	int		k;
	size_t	i;
	int		quote;
	t_list	result;
}			t_lex;
#endif
