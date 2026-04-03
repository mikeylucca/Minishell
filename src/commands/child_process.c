/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 16:46:40 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/08 16:54:57 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int create_child_process(void)
{
    pid_t pid;

    pid = fork();
    if(pid < 0)
    {
        shell()->exit_status = 1;
        error_exit("Fork Failed!", -1);
    }
    return (pid);
}

void    add_child_pid(pid_t pid)
{
    t_child_pid *new_pid;
    t_child_pid *current;

    new_pid = malloc(sizeof(t_child_pid));
    if(!new_pid)
    {
        perror("Minishell: malloc");
        return ;
    }
    new_pid->pid = pid;
    new_pid->next = NULL;
    if(!shell()->child_pids)
        shell()->child_pids = new_pid;
    else
    {
        current = shell()->child_pids;
        while(current->next)
            current = current->next;
        current->next = new_pid;
    }
    shell()->child_count++;
}

void    free_child_pids(void)
{
    t_child_pid *current;
    t_child_pid *next;

    current = shell()->child_pids;
    while(current)
    {
        next = current->next;
        free(current);
        current = next;
    }
    shell()->child_pids = NULL;
    shell()->child_count = 0;
}

void    wait_for_children(void)
{
    t_child_pid *current;
    int status;

    current = shell()->child_pids;
    status = 0;
    while(current)
    {
        waitpid(current->pid, &status, 0);
        if(WIFEXITED(status))
            shell()->exit_status = WEXITSTATUS(status);
        else if(WIFSIGNALED(status))
            shell()->exit_status = 128 + WTERMSIG(status);
        current = current->next;
        shell()->child_count--;
    }
}