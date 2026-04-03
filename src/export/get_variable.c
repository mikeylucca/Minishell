/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_variable.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:38:09 by misoares          #+#    #+#             */
/*   Updated: 2025/11/15 11:08:19 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
/*
This function should get and return as a string the value associated with the name
*/
char *get_variable(const char *label)
{
	int i;
	t_export *env;
	
	i = 0;
	env = shell()->exp;
	if (!label || label == NULL || !env || !env->label)
		return NULL;
	while (env->label[i])
	{
		if (ft_strncmp(env->label[i], label, ft_strlen(label)) == 0 &&
			ft_strlen(env->label[i]) == ft_strlen(label) &&
			ft_strcmp(env->value[i], "") != 0)
			return (ft_strdup(env->value[i]));
		i++;
	}
	return (NULL);
}


/// @brief This should check if the var name exists
/// @param name name of the variable that is being checked
/// @return True if exists, false if not.
bool	var_exists(const char *label)
{
	int i;
	t_export *env;

	i = 0;
	env = shell()->exp;
	if (!label || !env || !env->label)
		return false;
	while (env->label[i])
	{
		if (ft_strncmp(env->label[i], label, ft_strlen(label)) == 0 &&
			ft_strlen(env->label[i]) == ft_strlen(label) &&
			ft_strcmp(env->value[i], "") != 0)
			return (true);
		i++;
	}
	return (false);
}