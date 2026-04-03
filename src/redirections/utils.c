/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:01:44 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 16:40:43 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char *get_value(char *var_label)
{
    t_export *env;
    int i;

    env = shell()->exp;
    if(!env)
        return (NULL);
    i = 0;
    while(env->label && env->label[i])
    {
        if(ft_strncmp(env->label[i], var_label, word_size(var_label)) == 0 && ft_strcmp(env->value[i], "") != 0)
            return (ft_strdup(env->value[i]));
        i++;
    }
    return (NULL);
}