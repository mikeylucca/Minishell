/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:22:54 by misoares          #+#    #+#             */
/*   Updated: 2025/11/15 14:48:31 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	unset_error(char *str)
{
	ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
	ft_putstr_fd(str, STDERR_FILENO);
	ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
	return (EXIT_FAILURE);
}

static int	validate_unset_arg(char *arg)
{
	int	i;

	if (!arg || !arg[0])
		return (EXIT_FAILURE);
	if (ft_isdigit(arg[0]))
		return (unset_error(arg));
	i = 0;
	while (arg[i])
	{
		if (arg[i] == '/')
			return (unset_error(arg));
		if (arg[i] == '=')
			return (unset_error(arg));
		if (!ft_isalnum(arg[i]) && arg[i] != '_')
			return (unset_error(arg));
		i++;
	}
	return (EXIT_SUCCESS);
}

int	builtin_unset(int index)
{
	char	**input;
	int		i;
	int		status;

	input = shell()->input;
	status = EXIT_SUCCESS;
	if (!input[index + 1])
		return (EXIT_SUCCESS);
	i = index + 1;
	while (input[i])
	{
		if (validate_unset_arg(input[i]) == EXIT_SUCCESS)
			remove_variable(input[i]);
		else
			status = EXIT_FAILURE;
		i++;
	}
	return (status);
}
