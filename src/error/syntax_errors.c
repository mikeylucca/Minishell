/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_errors.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 18:43:25 by misoares          #+#    #+#             */
/*   Updated: 2025/11/12 22:26:34 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	invalid_redirection_sequence(int i)
{
	if (shell()->type[i] == OPERATORS &&
		(ft_strcmp(shell()->input[i], "<<") == 0
		|| ft_strcmp(shell()->input[i], ">>") == 0
		|| ft_strcmp(shell()->input[i], ">") == 0))
	{
		if (shell()->type[i + 1] == OPERATORS &&
			(ft_strcmp(shell()->input[i + 1], ">") == 0
			|| ft_strcmp(shell()->input[i + 1], "<") == 0
			|| ft_strcmp(shell()->input[i + 1], ">>") == 0
			|| ft_strcmp(shell()->input[i + 1], "<<") == 0))
		{
			ft_fdprintf(STDERR_FILENO, "minishell: syntax error near unexpected token `%s'\n",
				shell()->input[i + 1]);
			shell()->exit_status = 2;
			return (1);
		}
	}
	return (0);
}

static int pipe_syntax_error(void)
{
	int	i;

	if (!shell()->input || !shell()->input[0])
		return (0);
	if (!shell()->type || !shell()->quoted)
		return (0);
	i = ft_arraylen(shell()->input);
	if (shell()->type[0] == OPERATORS &&
		ft_strcmp(shell()->input[0], "|") == 0 &&
		!shell()->quoted[0])
	{
		ft_fdprintf(STDERR_FILENO, "minishell: "
			"syntax error near unexpected token `|'\n");
		shell()->exit_status = 2;
		return (1);
	}
	if (shell()->type[i - 1] == OPERATORS &&
		ft_strcmp(shell()->input[i - 1], "|") == 0 &&
		!shell()->quoted[i - 1])
	{
		ft_fdprintf(STDERR_FILENO, "minishell: "
			"can't handle open pipes\n");
		shell()->exit_status = 2;
		return (1);
	}
	return (0);
}
int check_syntax_errors(void)
{
	int i;

	if (!shell()->input || !shell()->type || !shell()->quoted)
		return (0);
	i = -1;
	if (pipe_syntax_error())
		return 1;
	while (shell()->input[++i])
	{
		if (shell()->type[i] == OPERATORS && 
			(ft_strcmp(shell()->input[i], "<<") == 0
			|| ft_strcmp(shell()->input[i], ">>") == 0
			|| ft_strcmp(shell()->input[i], "<") == 0)
			&& !shell()->quoted[i])
		{
			if (shell()->input[i + 1] && ft_strcmp(shell()->input[i + 1], "|") == 0 && !shell()->quoted[i + 1])
			{
				ft_printf("minishell: syntax error "
					"near unexpected token `%s'\n", shell()->input[i + 1]);
				shell()->exit_status = 2;
				return 1;
			}
		}
		if (invalid_redirection_sequence(i))
			return (1);
	}
	return 0;
}