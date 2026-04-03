/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_fallback.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:17:51 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/29 16:19:05 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void    exp_fallback(void)
{
    char *pwd_raw;
    char *processed_pwd;

    pwd_raw = getcwd(NULL, 0);
    if(!pwd_raw)
        error_exit("Failed to get current directory", -2);
    processed_pwd = ft_strjoin("PWD=", pwd_raw);
    shell()->exp = add_variable(processed_pwd);
    free(processed_pwd);
    shell()->exp = add_variable("SHLVL=1");
    shell()->exp = add_variable("_=/usr/bin/env");
    free(pwd_raw);
}
