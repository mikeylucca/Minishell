/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 16:39:58 by misoares          #+#    #+#             */
/*   Updated: 2025/11/15 14:49:05 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_numeric_string(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	get_exit_code(char **input, int index)
{
	int		code;
	char	*arg;

	arg = input[index + 1];
	if (!arg)
		code = shell()->exit_status;
	else if (is_numeric_string(arg))
		code = ft_atoi(arg) % 256;
	else
	{
		ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
		ft_putstr_fd(arg, STDERR_FILENO);
		ft_putendl_fd(": numeric argument required", STDERR_FILENO);
		code = 2;
	}
	return (code);
}

int	builtin_exit(int index)
{
	char	**input;
	int		code;

	input = shell()->input;
	ft_putendl_fd("exit", STDERR_FILENO);
	if (input[index + 1] && input[index + 2])
	{
		if (is_numeric_string(input[index + 1]))
		{
			ft_putendl_fd("minishell: exit: too many arguments", STDERR_FILENO);
			return (EXIT_FAILURE);
		}
		ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
		ft_putstr_fd(input[index + 1], STDERR_FILENO);
		ft_putendl_fd(": numeric argument required", STDERR_FILENO);
		clean_exit(2);
	}
	code = get_exit_code(input, index);
	clean_exit(code);
	return (EXIT_SUCCESS);
}
