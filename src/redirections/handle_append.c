/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_append.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:00:48 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 16:42:18 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int handle_append(char *input)
{
    if(!input)
    {
        ft_fdprintf(STDERR_FILENO, "Minishell: syntax error new unexpected token 'newline'\n");
        shell()->exit_status = 2;
        return(shell()->exit_status);
    }
    if(shell()->outfile != STDOUT_FILENO)
        close(shell()->outfile);
    shell()->outfile = open(input, O_WRONLY | O_CREAT | O_APPEND, PERMISSIONS);
    if(shell()->outfile < 0)
    {
        shell()->outfile = STDOUT_FILENO;
        ft_fdprintf(STDERR_FILENO, "Minishell: %s: %s\n", input, strerror(errno));
        shell()->exit_status = errno;
        return(1);
    }
    return (0);
}