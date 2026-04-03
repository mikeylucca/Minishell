/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 12:57:27 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/12/18 15:57:11 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"


/* I'm still missing 'redirected' */
void    init_shell(char **env)
{
    shell()->input = NULL;
    shell()->type = NULL;
    shell()->quoted = NULL;
    shell()->index = 0;
    shell()->infile = STDIN_FILENO;
    shell()->outfile = STDOUT_FILENO;
    shell()->exit_status = SUCCESS;
    shell()->redirected = 0;
    shell()->child_pids = NULL;
    shell()->child_count = 0;
    shell()->exp = ft_calloc(1, sizeof(t_export));
    if (!shell()->exp)
        error_exit("Failed to allocate export structure", -2);
    if(!env || !env[0])
        exp_fallback();
    else
    {
        shell()->exp = init_export(env);
        if(shell()->exp == NULL || !shell()->exp)
            error_exit("Failed to create env/exp!", -2);
    }
}

