/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirect.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 16:53:27 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 13:20:29 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int handle_redirect(int i)
{
    int value;
    int fd[2];
    char *delimiter;

    value = 0;
    if(ft_strcmp(shell()->input[i], "<<") == 0)
    {
        delimiter = ft_strdup(shell()->input[i + 1]);
        if (!delimiter)
            return (-1);
        value = handle_heredoc(delimiter, fd, shell()->quoted[i + 1]);
        free(delimiter);
    }
    else if(ft_strcmp(shell()->input[i], ">>") == 0)
        value = handle_append(shell()->input[i + 1]);
    else if(ft_strcmp(shell()->input[i], "<") == 0)
        value = handle_redirect_in(shell()->input[i + 1]);
    else if(ft_strcmp(shell()->input[i], ">") == 0)
        value = handle_redirect_out(shell()->input[i + 1]);
    shell()->redirected = 1;
    remove_two_entries(i, i + 1);
    return value;
}