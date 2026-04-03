/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 15:38:07 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 14:45:40 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	(*builtin_arr(char *str))(int index)
{
	static void	*builtins[7][2] = {
	{"echo", builtin_echo},
	{"cd", builtin_cd},
	{"pwd", builtin_pwd},
	{"export", builtin_export},
	{"unset", builtin_unset},
	{"env", builtin_env},
	{"exit", builtin_exit}
	};
	int			i;

	i = 0;
	while (i < 7)
	{
		if (str)
		{
			if (!ft_strncmp(builtins[i][0], str, ft_strlen(builtins[i][0]) + 1))
				return (builtins[i][1]);
		}
		i++;
	}
	return (NULL);
}

int	builtins(char **input)
{
	int	(*builtin_func)(int);

	if (!input || !input[0])
		return (0);
	builtin_func = builtin_arr(input[0]);
	if (builtin_func)
	{
		builtin_func(0);
		update(input[0]);
		return (1);
	}
	return (0);
}
