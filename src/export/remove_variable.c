/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 20:49:52 by misoares          #+#    #+#             */
/*   Updated: 2025/11/12 21:56:37 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	shift_arrays(t_export *exp, int index)
{
	int	j;

	j = index;
	while (exp->label[j + 1])
	{
		exp->label[j] = exp->label[j + 1];
		exp->value[j] = exp->value[j + 1];
		j++;
	}
	exp->label[j] = NULL;
	exp->value[j] = NULL;
}

void	remove_variable(char *label)
{
	t_export	*exp;
	int			i;

	exp = shell()->exp;
	if (!exp || !exp->label)
		return ;
	i = 0;
	while (exp->label[i])
	{
		if (ft_strcmp(exp->label[i], label) == 0)
		{
			free(exp->label[i]);
			if (exp->value[i])
				free(exp->value[i]);
			shift_arrays(exp, i);
			return ;
		}
		i++;
	}
}