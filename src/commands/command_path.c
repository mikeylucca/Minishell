/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:08:30 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 17:34:11 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static char *search(char **paths, char *command)
{
    size_t i;
    char *full_path;
    int exec_status;

    i = -1;
    while(paths[++i])
    {
        full_path = ft_strjoin(paths[i], "/");
        if(!full_path)
            break ;
        full_path = join_free_choose(full_path, command, 1);
        if(!full_path)
            break ;
        exec_status = check_executable(full_path, 0);
        if(exec_status == 0)
            break ;
        free(full_path);
        full_path = NULL;
        if(exec_status == 126)
            break ;
    }
    ft_free_array(paths, 0);
    return(full_path);
}

static char *search_command_path(char *command, char *path_env)
{
    char **paths;
    char *full_path;

    paths = ft_split(path_env, ':');
    if(!paths)
        return (NULL);
    full_path = search(paths, command);
    return(full_path);
}

static char *check_absolute_path(char *command)
{
    int exec_status;

    if(ft_strchr(command, '/'))
    {
        exec_status = check_executable(command, 1);
        if(exec_status == 0)
            return (ft_strdup(command));
    }
    return(NULL);
}

char *get_command_path(char *command)
{
    char *path_env;
    char *full_path;

    if(!command)
        return (NULL);
    path_env = get_value("PATH");
    if(!path_env)
        return (check_absolute_path(command));
    full_path = search_command_path(command, path_env);
    free(path_env);
    if(!full_path)
        return(check_absolute_path(command));
    return(full_path);
}