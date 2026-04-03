/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 12:41:15 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/12 21:52:52 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_shell	*shell(void)
{
	static t_shell shell;

	return (&shell);
}

int main(int ac, char **av, char **env)
{
	char *line;

	if (ac != 1 || av[1])
	{
		ft_printf("This program does not accept arguments\n");
		exit(0);
	}
	line = NULL;
	init_shell(env);
	if(isatty(STDIN_FILENO))
		display_prompt(line);
	else
	{
		line = get_next_line(STDIN_FILENO);
		while (line)
		{
			if (ft_strlen(line) > 0 && line[ft_strlen(line) - 1] == '\n')
				line[ft_strlen(line) - 1] = '\0';
			if (ft_strlen(line) > 0)
				execute_commands(line);
			else
				free(line);
			line = get_next_line(STDIN_FILENO);
		}
	}
	clean_exit(shell()->exit_status);
	return (0);
}
