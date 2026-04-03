/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirect_in.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:00:34 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 16:56:14 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int handle_redirect_in(char *input)
{
    if(!input)
    {
        ft_fdprintf(STDERR_FILENO, "Minishell: syntax error near unexpected token 'newline'\n");
        shell()->exit_status = 2;
        return (shell()->exit_status);
    }
    if(shell()->infile != STDIN_FILENO)
        close(shell()->infile);
    shell()->infile = open(input, O_RDONLY);
    if(shell()->infile < 0)
    {
        shell()->infile = STDIN_FILENO;
        ft_fdprintf(STDERR_FILENO, "Minishell: %s: %s\n", input, strerror(errno));
        shell()->exit_status = 1;
        return(1);
    }
    return (0);
}