/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_executable.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:18:08 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 17:27:13 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int rules(const char *command, struct stat stat_buf)
{
    if(S_ISDIR(stat_buf.st_mode))
    {
        shell()->exit_status = -4;
        return(-4);
    }
    if(!S_ISREG(stat_buf.st_mode))
    {
        shell()->exit_status = -5;
        return (-5);
    }
    if(access(command, X_OK) != 0)
    {
        shell()->exit_status = 126;
        return (126);
    }
    return (0);
}

int check_executable(const char *command, int flag)
{
    struct stat stat_buf;
    if(access(command, F_OK) != 0)
    {
        if(ft_strlen(ft_strrchr(command, '/')) == 1 && flag)
            shell()->exit_status = -7;
        else if(flag)
            shell()->exit_status = -6;
        else
            shell()->exit_status = 127;
        return (shell()->exit_status);
    }
    if(stat(command, &stat_buf) != 0)
        return (-1);
    return(rules(command, stat_buf));
}