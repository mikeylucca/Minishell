/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 15:52:20 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 11:34:58 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_exit_status(char *line)
{
	if (line)
		printf("%d%s: command not found\n", shell()->exit_status, line + 2);
	else
		printf("%d: command not found\n", shell()->exit_status);
}

void	cleanup_resources(void)
{
	if (shell()->input)
	{
		ft_free_str_array(shell()->input);
		shell()->input = NULL;
	}
	if (shell()->type)
	{
		free(shell()->type);
		shell()->type = NULL;
	}
	if (shell()->quoted)
	{
		free(shell()->quoted);
		shell()->quoted = NULL;
	}
}

int	execute_builtin(int index)
{
	int	(*builtin_func)(int);
	int	status;

	builtin_func = builtin_arr(shell()->input[index]);
	if (!builtin_func)
		return (0);
	status = builtin_func(index);
	shell()->exit_status = status;
	return (1);
}

void	update(char *command)
{
	char	*variable_str;
	char	*cmd_path;

	if (!command)
		return ;
	if (is_builtin(command))
		variable_str = join_free_choose("_=", command, 0);
	else
	{
		cmd_path = get_command_path(command);
		if (cmd_path)
			variable_str = join_free_choose("_=", cmd_path, 2);
		else
			variable_str = join_free_choose("_=", command, 0);
	}
	if (variable_str)
	{
		add_variable(variable_str);
		free(variable_str);
	}
}

static int	count_args(int start_index)
{
	int	count;
	int	i;

	count = 0;
	i = start_index;
	while (shell()->input[i] && shell()->type[i] == DEFAULT)
	{
		count++;
		i++;
	}
	return (count);
}

char	**duplicate_array(int start_index)
{
	char	**result;
	int		count;
	int		j;

	count = count_args(start_index);
	result = ft_calloc(count + 1, sizeof(char *));
	if (!result)
		return (NULL);
	j = 0;
	while (j < count)
	{
		result[j] = ft_strdup(shell()->input[start_index + j]);
		if (!result[j])
		{
			ft_free_str_array(result);
			return (NULL);
		}
		j++;
	}
	return (result);
}

void	reset_fd(void)
{
	if (shell()->infile != STDIN_FILENO)
	{
		close(shell()->infile);
		shell()->infile = STDIN_FILENO;
	}
	if (shell()->outfile != STDOUT_FILENO)
	{
		close(shell()->outfile);
		shell()->outfile = STDOUT_FILENO;
	}
}
