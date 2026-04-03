/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:12:48 by misoares          #+#    #+#             */
/*   Updated: 2025/11/22 13:55:59 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief Resets the shell's type and quoted arrays, returning the old quoted array.
 *
 * Frees the current type array and allocates a new one sized to the number of input tokens.
 * Also allocates a new quoted array, returning the previous quoted array for further use.
 * Used when the number of tokens changes (e.g., after removing or updating tokens).
 *
 * @return Pointer to the previous quoted array (must be freed by the caller), or NULL on allocation failure.
 */
static int *reset_types(void)
{
	int *quoted;

	if (shell()->type)
		free(shell()->type);
	shell()->type = ft_calloc(ft_arraylen(shell()->input) + 1, sizeof(int));
	if (!shell()->type)
		return (NULL);
	quoted = shell()->quoted;
	shell()->quoted = ft_calloc(ft_arraylen(shell()->input) + 1, sizeof(int));
	if (!shell()->quoted)
	{
		free(shell()->type);
		shell()->type = NULL;
		return (NULL);
	}
	return (quoted);
}


/**
 * @brief Removes a single entry from the shell's quoted and type arrays at the given index and updates metadata.
 *
 * This function reallocates the shell's quoted and type arrays, omitting the entry at the specified index.
 * It shifts all subsequent entries left, ensuring the arrays remain consistent after removal.
 * The function uses reset_types() to allocate new arrays and copies over the remaining values, skipping the removed index.
 * After updating, it frees the old quoted array.
 *
 * @param index The index of the entry to remove from the arrays.
 * @return void
 */
void	remove_and_update(int index)
{
	int		i;
	int		j;
	int		*quoted;

	quoted = reset_types();
	if (!quoted)
		return ;
	i = -1;
	j = 0;
	while (++i < (int) ft_arraylen(shell()->input) + 1)
	{
		if (i != index)
		{
			shell()->quoted[j] = quoted[i];
			shell()->type[j] = set_type(j);
			j++;
		}
	}
	if (quoted)
		free(quoted);
}
/**
 * @brief Removes a single entry from the shell's input, quoted, and type arrays at the given index.
 *
 * After removing the entry at 'index', shifts all subsequent entries left and updates the quoted and type arrays.
 * Uses reset_types() to allocate new arrays and copies over the remaining values, skipping the removed index.
 *
 * @param index The index of the entry to remove from the arrays.
 * @return void
 */
void	remove_single_entry(int index)
{
	int		i;
	int		j;
	int		*quoted;
	char	**new_input;
	int		array_len;

	array_len = ft_arraylen(shell()->input);
	new_input = ft_calloc(array_len, sizeof(char *));
	if (!new_input)
		return ;
	i = -1;
	j = 0;
	while (++i < array_len)
	{
		if (i != index)
			new_input[j++] = shell()->input[i];
		else
			free(shell()->input[i]);
	}
	new_input[j] = NULL;
	free(shell()->input);
	shell()->input = new_input;
	quoted = reset_types();
	if (!quoted)
		return ;
	i = -1;
	j = 0;
	while (++i < array_len)
	{
		if (i != index)
		{
			shell()->quoted[j] = quoted[i];
			shell()->type[j] = set_type(j);
			j++;
		}
	}
	if (quoted)
		free(quoted);
}

/**
 * @brief Removes two entries from the shell's input, quoted, and type arrays at the given indices.
 *
 * After removing the entries at indices 'i' and 'j', shifts all subsequent entries left and updates the quoted and type arrays.
 * Uses reset_types() to allocate new arrays and copies over the remaining values, skipping the removed indices.
 *
 * @param i The first index to remove.
 * @param j The second index to remove.
 * @return void
 */

void	remove_two_entries(int i, int j)
{
	int		k;
	int		l;
	int		*quoted;
	char	**new_input;
	int		array_len;

	array_len = ft_arraylen(shell()->input);
	new_input = ft_calloc(array_len - 1, sizeof(char *));
	if (!new_input)
		return ;
	k = -1;
	l = 0;
	while (++k < array_len)
	{
		if (k != i && k != j)
			new_input[l++] = shell()->input[k];
		else
			free(shell()->input[k]);
	}
	new_input[l] = NULL;
	free(shell()->input);
	shell()->input = new_input;
	quoted = reset_types();
	if (!quoted)
		return ;
	k = -1;
	l = 0;
	while (++k < array_len)
	{
		if (k != i && k != j)
		{
			shell()->quoted[l] = quoted[k];
			shell()->type[l] = set_type(l);
			l++;
		}
	}
	if (quoted)
		free(quoted);
}
/**
 * @brief Updates the quote state in the parsing state struct based on the current character.
 *
 * Sets the quote state to 1 (single quote) or 2 (double quote) when entering a quoted section,
 * and resets it to 0 when the corresponding closing quote is found.
 *
 * @param input The input string being parsed.
 * @param state Pointer to the parsing state struct, which contains the current quote state and index.
 * @return void
 */

void	quote_state(char *input, t_lex *state)
{
	if (state->quote == 0)
	{
		if (input[state->i] == '\'')
			state->quote = 1;
		if (input[state->i] == '\"')
			state->quote = 2;
	}
	else if ((input[state->i] == '\'' && state->quote == 1)
		|| (input[state->i] == '\"' && state->quote == 2))
		state->quote = 0;
}
/**
 * @brief Main parser entry point for the shell.
 *
 * Splits the input string into tokens, stores them in the shell structure, and sets the exit status.
 * Frees the input string after processing.
 *
 * @param input The input string to parse.
 * @return void
 */

void	parser(char *input)
{
	if (!input)
		return ;
	split_shell_lst(input);

	if (!shell()->input || !shell()->type)
	{
		shell()->exit_status = 1;
		free(input);
		return ;
	}
	shell()->exit_status = 0;
	free(input);
}
