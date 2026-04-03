/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 16:52:37 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 23:09:15 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(int index)
{
	t_export	*exp;
	int			i;
	int			output_fd;

	(void)index;
	exp = shell()->exp;
	output_fd = shell()->outfile;
	if (!exp || !exp->label || !exp->value)
		return (EXIT_FAILURE);
	i = 0;
	while (exp->label[i])
	{
		if (exp->value[i])
		{
			ft_putstr_fd(exp->label[i], output_fd);
			ft_putchar_fd('=', output_fd);
			ft_putendl_fd(exp->value[i], output_fd);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}
