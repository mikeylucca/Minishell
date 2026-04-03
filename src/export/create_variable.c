/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:44:50 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 15:40:53 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	expand_arrays(t_export *variables, char *label, char *value)
{
	char	**new_labels, **new_values;
	int		i;
	new_labels = ft_calloc(ft_arraylen(variables->label) + 2, sizeof(char *));
	new_values = ft_calloc(ft_arraylen(variables->label) + 2, sizeof(char *));
	if (!new_labels || !new_values)
		return;
	i = 0;
	while (variables->label && variables->label[i])
	{
		new_labels[i] = ft_strdup(variables->label[i]);
		if (variables->value && variables->value[i])
			new_values[i] = ft_strdup(variables->value[i]);
		else
			new_values[i] = NULL;
		i++;
	}
	new_labels[i] = ft_strdup(label);
	if (value)
		new_values[i] = ft_strdup(value);
	else
		new_values[i] = NULL;
	ft_free_array(variables->label, 0);
	ft_free_array(variables->value, 0);
	variables->label = new_labels;
	variables->value = new_values;
}

t_export	*create_variable(t_export *variables, char *label, char *value)
{
	if (!variables || !label)
		return (variables);
	expand_arrays(variables, label, value);
	return (variables);
}
