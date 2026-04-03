/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_fail.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 20:15:48 by misoares          #+#    #+#             */
/*   Updated: 2025/10/21 15:34:56 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*free_fail(char **env, char **args, char *path)
{
	if (path)
		free(path);
	path = ft_strdup(args[0]);
	ft_free_array(env, 0);
	ft_free_array(args, 0);
	return (path);
}