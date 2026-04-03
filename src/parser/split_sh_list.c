/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_sh_list.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:24:59 by misoares          #+#    #+#             */
/*   Updated: 2025/11/22 14:04:27 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	word_size(char *str)
{
	int	i;

	i = 0;
	while (str[i] && (ft_isalpha(str[i]) || ft_isdigit(str[i])
			|| str[i] == '_'))
		i++;
	return (i);
}

/**
 * @brief Handles the parsing of a dollar sign ($) in the input string, updating the current token and index.
 * @param cur Pointer to the current token string being built.
 * @param input The input string to parse.
 * @param pState Pointer to the parsing state structure (contains index and quote status).
 * @return The updated index after processing the dollar sign.
 */
int dollar_sign_lst(char **current, char *input, t_lex *pState)
{
	if (word_size(input + pState->i + 1))
		pState->i += word_size(input + pState->i + 1) + 1;
	else
	{
		*current = strjoin_char(*current, input[pState->i], 1);
		pState->i++;
	}
	return (pState->i);
}


/**
 * @brief Handles operator tokens (like >, >>, <, <<) in the input, adds them to the parsing list, and sets their type.
 * @param lst Pointer to the head of the parsing list.
 * @param new_node Pointer to a node being built (may be added to the list).
 * @param pState Pointer to the parsing state structure (contains index and quote status).
 * @param input The input string to parse.
 * @return The updated head of the parsing list.
 */
static t_token *operator_handler(t_token **lst,
		t_token **new_node, t_lex *pState, char *input)
{
	t_token   *temp_node;
	char *substr;

	if ((*new_node) && (*new_node)->content)
	{
		sh_lstadd_back(lst, *new_node);
		*new_node = NULL;
	}
	if (input[pState->i] == '>' && input[pState->i + 1] == '>')
		add_operator(lst, ">>", pState);
	else if (input[pState->i] == '<' && input[pState->i + 1] == '<')
		add_operator(lst, "<<", pState);
	else
	{
		substr = ft_substr(input, pState->i, 1);
		if (!substr)
			return (NULL); // Signal allocation failure
		temp_node = sh_lstnew(substr, pState->quote);
		if (!temp_node)
		{
			free(substr); // Signal allocation failure
			return (NULL);
		}
		sh_lstadd_back(lst, temp_node);
		pState->i++;
	}
	return (*lst);
}


/**
 * @brief Main loop for splitting the input string into tokens and building the parsing list.
 * @param lst Pointer to the head of the parsing list.
 * @param input The input string to parse.
 * @param pState Pointer to the parsing state structure (contains index and quote status).
 * @return The head of the completed parsing list.
 */
static t_token *split_loop(t_token **lst, char *input, t_lex *pState)
{
	t_token *newNode;

	newNode = NULL;
	while (pState->i < ft_strlen(input))
	{
		quote_state(input, pState);
		if (pState->quote == 0 && (ft_strchr("|><&", input[pState->i])))
		{
			*lst = operator_handler(lst, &newNode, pState, input);
			if (!*lst)
				return (NULL); // Propagate alloc failure.
		}
		else if (pState->quote == 0 && input[pState->i] == ' ')
		{
			if (newNode && newNode->content)
			{
				sh_lstadd_back(lst, newNode);
				newNode = NULL;
			}
			pState->i++;
		}
		else
			pState = tokenize_next(lst, &newNode, input, pState);
	}
	if (newNode)
	{
		if (newNode->content)
			sh_lstadd_back(lst, newNode);
		else
		{
			// Free the node properly
			if (newNode->content)
				free(newNode->content);
			free(newNode);
		}
	}
	return (*lst);
}


/**
 * @brief Entry point for splitting the shell input into a list of tokens and storing them.
 * @param input The input string to parse and tokenize.
 * @return void
 */
void split_shell_lst(char *input)
{
	t_lex	pState;
	t_token	*result;

	if (!input)
		return ;
	result = NULL;
	pState.i = 0;
	pState.quote = 0;
	result = split_loop(&result, input, &pState);
	// Check if parsing failed (allocation error or unclosed quotes)
	if (!result)
	{
		shell()->exit_status = 1;
		return ;
	}
	// Check for unclosed quotes
	if (pState.quote != 0)
	{
		free_token_list(result);
		shell()->exit_status = 1;
		return ;
	}
	store_tokens(result, 0);
}
