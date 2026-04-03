/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 16:55:39 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/13 22:36:48 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include <stdlib.h>
#include <unistd.h>

static void	heredoc_sigint(int sig)
{
	(void)sig;
	write(STDERR_FILENO, "\n", 1);
	exit(130);
}

static void	write_heredoc_line(int fd, char *line, int should_expand)
{
	char	*expanded;

	if (!should_expand)
	{
		expanded = expand_heredoc_vars(line);
		if (expanded)
		{
			write(fd, expanded, ft_strlen(expanded));
			free(expanded);
		}
	}
	else if (line)
		write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
}

static void	heredoc_child(char *delimiter, int pipe_fd, int should_expand)
{
	char	*line;

	signal(SIGINT, heredoc_sigint);
	while (1)
	{
		line = readline(HEREDOC_MSG);
		if (!line)
		{
			ft_fdprintf(STDERR_FILENO, 
				"\nminishell: warning: here-document delimited by end-of-file (wanted `%s')\n",
				delimiter);
			break ;
		}
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		write_heredoc_line(pipe_fd, line, should_expand);
		free(line);
	}
	close(pipe_fd);
	exit(0);
}

int	handle_heredoc(char *delimiter, int fd[2], int is_quoted)
{
	pid_t	pid;
	int		status;

	if (!delimiter)
	{
		ft_fdprintf(STDERR_FILENO, 
			"minishell: syntax error near unexpected token `newline'\n");
		shell()->exit_status = 2;
		return (1);
	}
	if (shell()->outfile != STDOUT_FILENO)
		close(shell()->outfile);
	shell()->outfile = STDOUT_FILENO;
	if (shell()->infile != STDIN_FILENO)
		close(shell()->infile);
	if (pipe(fd) < 0)
		return (perror("minishell"), 1);
	shell()->heredoc = 1;
	pid = fork();
	if (pid < 0)
		return (perror("minishell"), close(fd[0]), close(fd[1]), 1);
	if (pid == 0)
	{
		close(fd[0]);
		heredoc_child(delimiter, fd[1], is_quoted);
	}
	close(fd[1]);
	waitpid(pid, &status, 0);
	shell()->heredoc = 0;
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
	{
		shell()->exit_status = 130;
		close(fd[0]);
		write(STDOUT_FILENO, "\n", 1);
		return (1);
	}
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		shell()->exit_status = 130;
		close(fd[0]);
		write(STDOUT_FILENO, "\n", 1);
		return (1);
	}
	if (WIFEXITED(status))
		shell()->exit_status = WEXITSTATUS(status);
	shell()->infile = fd[0];
	return (0);
}
