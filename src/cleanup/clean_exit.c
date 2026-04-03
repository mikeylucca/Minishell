/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 15:40:28 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 16:43:20 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void    clean_exit(int exit_status)
{
	t_child_pid *current;
	int status;

	current = shell()->child_pids;
	status = 0;
	while(current)
	{
		waitpid(current->pid, &status, 0);
		if (WIFEXITED(status))
			shell()->exit_status = WEXITSTATUS(status);
		else if(WIFSIGNALED(status))
			shell()->exit_status = 128 + WTERMSIG(status);
		current = current->next;
	}
	cleanup_resources();
	if(shell()->infile != STDIN_FILENO)
		close(shell()->infile);
	if(shell()->outfile != STDOUT_FILENO)
		close(shell()->outfile);
	free_child_pids();
	free_export(NULL);
	free_export(shell()->exp);
	exit(exit_status);
}
