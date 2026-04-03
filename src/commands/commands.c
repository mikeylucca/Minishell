/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 19:01:58 by misoares          #+#    #+#             */
/*   Updated: 2025/12/18 16:41:10 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	get_highest_priority(void)
{
	int		i;
	int		j;
	t_type	highest;

	i = -1;
	j = 0;
	highest = DEFAULT;
	while (shell()->input[++i])
	{
		if (shell()->type[i] > highest)
		{
			highest = shell()->type[i];
			j = i;
		}
	}
	return (j);
}

void	execute(char **input, int infile, int outfile)
{
	char	*command_path;
	char	**exp;

	if (!input || !input[0])
	{
		shell()->exit_status = 127;
		clean_exit(127);
	}
	command_path = get_command_path(input[0]);
	if (!command_path)
	{
		command_path = free_fail(NULL, input, command_path);
		ft_printf("MINISHELL: ERROR: %s\n", command_path);
		free(command_path);
		clean_exit(shell()->exit_status);
	}
	if (infile != STDIN_FILENO)
		close(infile);
	if (outfile != STDOUT_FILENO)
		close(outfile);
	exp = env();
	execve(command_path, input, exp);
	command_path = free_fail(exp, input, command_path);
	if (errno == 8)
	{
		ft_printf("MINISHELL: ERROR: %s\n", command_path);
		free(command_path);
		clean_exit(126);
	}
	ft_printf("MINISHELL: ERROR: %s\n", command_path);
	free(command_path);
	clean_exit(-1);
}

void	run_command(char **input, int infile, int outfile)
{
	pid_t	pid;

	pid = create_child_process();
	if (pid == 0)
	{
		if (infile != STDERR_FILENO && dup2(infile, STDIN_FILENO) < 0)
		{
			if (errno == 9 && infile == -1)
				error_exit("Dup2 failed for infile", 0);
			else
				error_exit("Dup2 failed for infile", -1);
		}
		if (outfile != STDOUT_FILENO && dup2(outfile, STDOUT_FILENO) < 0)
			error_exit("Dup2 failed for outfile", -1);
		execute(input, infile, outfile);
	}
	else if (pid > 0)
	{
		update(input[0]);
		add_child_pid(pid);
	}
}

static void	execute_command_loop(void)
{
	int		i;
	char	**aux;

	i = 0;
	aux = NULL;
	if (!shell()->input || !shell()->input[0])
		return ;
	while (shell()->input[0])
	{
		i = get_highest_priority();
		
		if (is_redirect(shell()->input[i]))
		{
			if (handle_redirect(i))
				break ;
		}
		else if (is_special(shell()->input[i]))
		{
			if (pipe_handler(i))
				break ;
		}
		else
		{
			if (is_builtin(shell()->input[i]))
			{
				if (shell()->infile != STDIN_FILENO)
				{
					close(shell()->infile);
					shell()->infile = STDIN_FILENO;
				}
				execute_builtin(i);
				update(shell()->input[i]);
			}
			else
			{
				aux = duplicate_array(i);
				if (aux)
				{
					run_command(aux, shell()->infile, shell()->outfile);
					ft_free_array(aux, 0);
				}
			}
			break ;
		}
	}
}

void	execute_commands(char *line)
{
	if (ft_strncmp(line, "$?", 2) == 0)
	{
		print_exit_status(line);
		free(line);
		return ;
	}
	parser(line);

	if (check_syntax_errors())
	{
		cleanup_resources();
		return ;
	}
	execute_command_loop();
	reset_fd();
	wait_for_children();
	cleanup_resources();
}
