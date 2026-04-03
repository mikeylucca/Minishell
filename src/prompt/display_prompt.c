/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_prompt.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 17:30:00 by misoares          #+#    #+#             */
/*   Updated: 2025/11/12 22:06:07 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief used to check if the number of quotes is correct
 * @param char *str the string that will be checked
 * @return int (1) if is missing a single quote ('); 2 if its missing a double
 * quote ("); 0 if all is ok
 */
static int	check_quotes(char *str)
{
	int	i;
	int	open;

	i = -1;
	open = 0;
	while (str[++i])
	{
		if (open == 0)
		{
			if (str[i] == '\'')
				open = 1;
			if (str[i] == '\"')
				open = 2;
		}
		else if ((str[i] == '\'' && open == 1)
			|| (str[i] == '\"' && open == 2))
			open = 0;
	}
	return (open);
}

/**
 * @brief Handles multi-line user input when quotes are not closed.
 *
 * If the input line contains an unclosed single or double quote,
 * this function repeatedly prompts the user with "squote> " or "dquote> "
 * until the quote is closed or the user sends EOF. Each new line is appended
 * to the original input. If EOF is encountered, all allocated memory is freed
 * and NULL is returned. Otherwise, the completed line with all user input is returned.
 *
 * @param line The initial user input line.
 * @return The completed line with all input, or NULL if EOF is encountered.
 */
char *handle_quote(char *line)
{
	char	*quote_input;
	char	*old_line;

	while (check_quotes(line) != 0)
	{
		if (check_quotes(line) == 1)
			quote_input = readline("squote> ");
		else
			quote_input = readline("dquote> ");
		if (!quote_input)
		{
			free(line);
			return (NULL);
		}
		old_line = line;
		line = join_free_choose(line, "\n", 0);
		free(old_line);
		old_line = line;
		line = join_free_choose(line, quote_input, 0);
		free(old_line);
		free(quote_input);
		if (!line)
			return (NULL);
	}
	return (line);
}

static int get_prompt(char **line, char *prompt)
{
	*line = readline(prompt);
	if (!*line)
	{
		return (1);
	}
	if (*line[0] != '\0')
		add_history(*line);
	if (ft_strcmp(prompt, "dquote> ") != 0 && ft_strcmp(prompt, "squote> ") != 0)
	{
		*line = handle_quote(*line);
		if (!*line)
			return (1);
	}
	else
		return 3;
	return 0;
}

/**
 * @brief Main loop to display the shell prompt and process user input.
 *
 * Continuously displays the prompt, reads user input, and processes commands.
 * Handles special cases such as EOF (Ctrl+D), empty input, and multi-line input
 * when quotes are not closed. If EOF is detected, prints "exit" and terminates
 * the loop. If the input is empty, frees the line and prompts again. Otherwise,
 * passes the input to the command execution function.
 *
 * @param line Unused initial value; will be set by the function.
 */
char	*display_prompt(char *line)
{
	int ret;

	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		ret = get_prompt(&line, READLINE_MSG);
		if (ret == 1)
		{
			printf("exit\n");
			break;
		}
		if (ret == 3)
			continue;
		if (line[0] == '\0')
		{
			free(line);
			continue ;
		}
		execute_commands(line);
	}
	return (line);
}
