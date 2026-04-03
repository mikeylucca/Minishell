/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:07:36 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 23:09:15 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	export_error(char *str)
{
	ft_putstr_fd("minishell: export: `", STDERR_FILENO);
	ft_putstr_fd(str, STDERR_FILENO);
	ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
	return (EXIT_FAILURE);
}

static int	check_valid_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (0);
	return (1);
}

static int	validate_identifier(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (EXIT_FAILURE);
	if (ft_isdigit(str[0]))
		return (export_error(str));
	if (str[0] == '=')
		return (export_error(str));
	while (str[i] && str[i] != '=')
	{
		if (check_valid_char(str[i]))
			return (export_error(str));
		i++;
	}
	return (EXIT_SUCCESS);
}

static void	print_export(void)
{
	t_export	*exp;
	int			i;
	int			output_fd;

	exp = shell()->exp;
	output_fd = shell()->outfile;
	if (!exp || !exp->label)
		return ;
	i = 0;
	while (exp->label[i])
	{
		if (exp->value && exp->value[i])
			ft_fdprintf(output_fd, "declare -x %s=\"%s\"\n", exp->label[i], exp->value[i]);
		else
			ft_fdprintf(output_fd, "declare -x %s\n", exp->label[i]);
		i++;
	}
}

int	builtin_export(int index)
{
	char	**input;
	int		i;
	int		status;

	input = shell()->input;
	status = EXIT_SUCCESS;
	if (!input[index + 1])
	{
		print_export();
		return (EXIT_SUCCESS);
	}
	i = index + 1;
	while (input[i])
	{
		if (validate_identifier(input[i]) == EXIT_SUCCESS)
		{
			add_variable(input[i]);
		}
		else
			status = EXIT_FAILURE;
		i++;
	}
	return (status);
}
