/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 21:15:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/12/18 16:05:18 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void child_handling(int pipefd[2], char **temp)
{
	char **saved_input;

	if (shell()->outfile != STDOUT_FILENO && shell()->redirected == 1)
		close(pipefd[1]);
	else
		shell()->outfile = pipefd[1];
	if (shell()->infile != STDIN_FILENO)
	{
		if (dup2(shell()->infile, STDIN_FILENO) < 0)
			error_exit("Minishell: Pipe dup2: Input failed", -1);
	}
	if (shell()->outfile != STDOUT_FILENO)
	{
		if (dup2(shell()->outfile, STDOUT_FILENO) < 0)
			error_exit("Minishell: Pipe dup2: Output failed", -1);
	}
	saved_input = shell()->input;
	shell()->input = temp;
	if (temp && builtins(temp))
	{
		shell()->input = saved_input;
		fflush(stdout);
		ft_free_array(temp, 0);
		clean_exit(shell()->exit_status);
	}
	shell()->input = saved_input;
	if (shell()->infile != STDIN_FILENO)
		close(shell()->infile);
	if (shell()->outfile != STDOUT_FILENO)
		close(shell()->outfile);
	execute(temp, shell()->infile, shell()->outfile);
}

static void parent_handling(pid_t pid, int pipefd[2])
{
	close(pipefd[1]);
	add_child_pid(pid);
	if(shell()->outfile != STDOUT_FILENO)
	{
		close(shell()->outfile);
		shell()->outfile = STDOUT_FILENO;
	}
	if(shell()->infile != STDIN_FILENO)
		close(shell()->infile);
	shell()->infile = pipefd[0];
}

static void piper(char **temp)
{
	pid_t pid;
	int pipefd[2];
	
	if(pipe(pipefd) < 0)
	{
		perror("Minishell: Pipe error!");
		shell()->exit_status = 1;
		return ;
	}
	pid = create_child_process();
	if (pid == 0)
	{
		close(pipefd[0]);
		if(shell()->outfile != STDOUT_FILENO && shell()->redirected == 0)
		{
			close(shell()->outfile);
			shell()->outfile = pipefd[1];
		}
		child_handling(pipefd, temp); // todo
	}
	else
		parent_handling(pid, pipefd); // todo
	shell()->redirected = 0;
}

static char **pipe_dupped_array(int index)
{
	char	**temp;
	int		i;

	temp = NULL;
	if(!shell()->input || index >= (int)ft_arraylen(shell()->input))
		return NULL;
	if(index == 0)
		return NULL;
	i = -1;
	while (++i < index)
		temp = append_to_array(temp, 0, shell()->input[i], 1);
	i = index;
	while (i >= 0)
	{
		remove_single_entry(0);
		i--;
	}
	return (temp);
}

int	pipe_handler(int index)
{
	char **temp;
	
	if(ft_strcmp(shell()->input[index], "|") == 0)
	{
		temp = pipe_dupped_array(index);
		piper(temp);
		ft_free_array(temp, 0);
	}
	return 0;
}

