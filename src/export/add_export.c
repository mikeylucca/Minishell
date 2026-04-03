/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_export.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 13:25:10 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 11:11:28 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"


int	update_variable(t_export *variables, char *label, char *value)
{
	int	i;

	if (!variables || !variables->label || !label)
		return (0);
	i = 0;
	while (variables->label[i])
	{
		if (ft_strcmp(variables->label[i], label) == 0)
		{
			if (variables->value[i])
				free(variables->value[i]);
			variables->value[i] = ft_strdup(value);
			return (1);
		}
		i++;
	}
	return (0);
}



t_export	*add_variable(char *variable_to_add)
{
	t_export	*variables;
	char		*label;
	char		*value;
	char		*equal_sign;

	variables = shell()->exp;
	if (!variables || !variable_to_add)
		return (NULL);
	equal_sign = ft_strchr(variable_to_add, '=');
	if (!equal_sign)
	{
		label = ft_strdup(variable_to_add);
		value = NULL;
	}
	else
	{
		label = ft_substr(variable_to_add, 0, equal_sign - variable_to_add);
		value = ft_strdup(equal_sign + 1);
	}
	if (update_variable(variables, label, value))
	{
		free(label);
		free(value);
		return (variables);
	}
	variables = create_variable(variables, label, value);
	free(label);
	free(value);
	return (variables);
}
