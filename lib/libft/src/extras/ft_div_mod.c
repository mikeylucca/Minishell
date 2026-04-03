/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_div_mod.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 11:22:07 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/02/11 11:42:18 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

long    ft_div_mod(long left_value, long right_value, char *operator, int *error)
{
    if(right_value == 0)
    {
        *error = 1;
        return 0;
    }
    if(ft_strcmp(operator, "/") == 0)
        return (left_value / right_value);
    return (left_value % right_value);
}