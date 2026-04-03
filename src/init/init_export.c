/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_export.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:32:39 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 15:12:37 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_export *init_export(char **env)
{
    t_export *variables;
    char **processed_variables;
    int i;

    variables = shell()->exp;
    if(!variables)
        return (NULL);
    variables->label = ft_calloc(sizeof(char *), (ft_arraylen(env) + 1));
    if(!variables->label)
        return (NULL);
    variables->value = ft_calloc(sizeof(char *), (ft_arraylen(env) + 1));
    if(!variables->value)
        return (NULL);
    i = 0;
    while(env[i])
    {
        processed_variables = ft_split(env[i], '=');
        if(!processed_variables)
            return(free_export(variables));
        variables->label[i] = ft_strdup(processed_variables[0]);
        if(processed_variables[1])
            variables->value[i] = ft_strdup(processed_variables[1]);
        else
            variables->value[i] = ft_strdup("");
        ft_free_array(processed_variables, 0);
        i++;
    }
    return (variables);
}

char **env(void)
{
    char **env;
    int i;
    
    env = ft_calloc(ft_arraylen(shell()->exp->label) + 1, sizeof(char *));
    i = -1;
    while(shell()->exp->label[++i])
    {
        env[i] = ft_strjoin(shell()->exp->label[i], "=");
        env[i] = join_free_choose(env[i], shell()->exp->value[i], 1);
    }
    return (env);
}