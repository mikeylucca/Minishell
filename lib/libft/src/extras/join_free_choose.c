/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_free_choose.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 13:14:15 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/29 15:08:49 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

static char *copy_str(char *str, char *result, size_t *i)
{
    if(str)
    {
        while(str[*i])
        {
            result[*i] = str[*i];
            (*i)++;
        }
    }
    return (result);
}

char *join_free_choose(char *str1, char *str2, int which)
{
    char *result;
    size_t i;
    size_t j;

    if(!str1 && !str2)
        return (ft_strdup(""));
    result = ft_calloc(ft_strlen(str1) + ft_strlen(str2) + 1, sizeof(char));
    if(!result)
        return (NULL);
    i = 0;
    if(str1)
    {
        result = copy_str(str1, result, &i);
        if(which == 1 || which == 3)
            free(str1);
    }
    j = -1;
    if(str2)
    {
        while(str2[++j])
            result[i++] = str2[j];
        if(which == 2 || which == 3)
            free(str2);
    }
    return (result);
}
