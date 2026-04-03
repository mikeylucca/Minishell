/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 15:20:42 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 23:09:15 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(int index)
{
	char	cwd[PATH_MAX];
	int		output_fd;

	(void)index;
	output_fd = shell()->outfile;

	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		ft_fdprintf(output_fd, "%s\n", cwd);
		return (0);
	}
	return (1);
}
