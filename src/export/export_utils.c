/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:41:11 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/09/27 13:48:40 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void    *free_export(t_export *exp)
{
    if(exp)
    {
        if(exp->value)
            ft_free_array(exp->value, ft_arraylen(exp->label));
        if(exp->label)
            ft_free_array(exp->label, 0);
        free(exp);
    }
    else if (shell()->exp)
    {
        if(shell()->exp->value)
            ft_free_array(shell()->exp->value, ft_arraylen(shell()->exp->label));
        if(shell()->exp->label)
            ft_free_array(shell()->exp->label, 0);
        free(shell()->exp);
        shell()->exp = NULL;
    }
    return (NULL);
}