/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 15:31:11 by misoares          #+#    #+#             */
/*   Updated: 2025/12/18 15:57:11 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*find_path_ret(char *str)
{
	char	*value;

	value = get_variable(str);
	if (!value)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(str, STDERR_FILENO);
		ft_putendl_fd("not set", STDERR_FILENO);
		return (NULL);
	}
	return (value);
}

static int	specified_path(char *var_name)
{
	char	*path;
	int		ret;

	path = find_path_ret(var_name);
	if (!path)
		return (1);
	ret = chdir(path);
	free(path);
	if (ret != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd(var_name, STDERR_FILENO);
		ft_putendl_fd("not set", STDERR_FILENO);
	}
	return (ret);
}

static void	update_pwd_exp(void)
{
	char	cwd[PATH_MAX];
	char	*old_pwd;
	char	*tmp;

	old_pwd = get_variable("PWD");
	if (old_pwd && getcwd(cwd, sizeof(cwd)))
	{
		tmp = ft_strjoin("OLDPWD=", old_pwd);
		if (tmp)
		{
			add_variable(tmp);
			free(tmp);
		}
		tmp = ft_strjoin("PWD=", cwd);
		if (tmp)
		{
			add_variable(tmp);
			free(tmp);
		}
		free(old_pwd);
	}
	else if (old_pwd)
		free(old_pwd);
}

int	builtin_cd(int index)
{
	int		ret;
	char	*path;

	path = shell()->input[index + 1];
	if (!path)
		ret = specified_path("HOME");
	else
	{
		ret = chdir(path);
		if (ret != 0)
		{
			ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
			ft_putstr_fd(path, STDERR_FILENO);
			perror(" ");
		}
	}
	if (ret != 0)
		return (EXIT_FAILURE);
	update_pwd_exp();
	return (EXIT_SUCCESS);
}
