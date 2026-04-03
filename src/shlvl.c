/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shlvl.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 20:33:23 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 22:51:52 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	update_shell_level(char **envp)
{
	int		i;
	int		shell_level;
	char	*new_shell_level;
	char	*tmp;

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "SHLVL=", 6) == 0)
		{
			shell_level = ft_atoi(envp[i] + 6);
			shell_level++;
			new_shell_level = ft_itoa(shell_level);
			tmp = ft_strjoin("SHLVL=", new_shell_level);
			free(envp[i]);
			envp[i] = tmp;
			free(new_shell_level);
			return ;
		}
		i++;
	}
}
