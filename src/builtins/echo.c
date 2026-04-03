/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 16:17:10 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 23:09:15 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_lines(int start, int fd)
{
	int		i;
	char	**str;

	str = shell()->input;
	i = start;
	while (str[i])
	{
		ft_putstr_fd(str[i], fd);
		i++;
		if (str[i])
			ft_putchar_fd(' ', fd);
	}
}

static bool	is_valid_n_flag(char *str)
{
	int	j;

	if (!str || str[0] != '-' || str[1] != 'n')
		return (false);
	j = 1;
	while (str[j] == 'n')
		j++;
	if (str[j] == '\0')
		return (true);
	return (false);
}

int	builtin_echo(int index)
{
	int		i;
	bool	n_flag;
	char	**input;
	int		output_fd;

	input = shell()->input;
	output_fd = shell()->outfile;
	i = index + 1;
	n_flag = false;
	while (input[i] && is_valid_n_flag(input[i]))
	{
		n_flag = true;
		i++;
	}
	print_lines(i, output_fd);
	if (!n_flag)
		ft_putchar_fd('\n', output_fd);
	return (EXIT_SUCCESS);
}
