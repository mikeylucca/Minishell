/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_str_array.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 16:00:14 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/10/21 16:02:22 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

void   ft_free_str_array(char **array)
{
    int i;

    if(!array)
        return;

    i = -1;
    while(array[++i])
        free(array[i]);
    free(array);
}