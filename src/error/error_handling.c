/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 13:06:38 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/09/17 18:39:30 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void    error_exit(char *error, int status)
{
	if (error)
		printf("MINISHELL: ERROR: %s\n", error);
	clean_exit(status);
}