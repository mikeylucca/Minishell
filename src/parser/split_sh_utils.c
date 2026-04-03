/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_sh_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:21:04 by misoares          #+#    #+#             */
/*   Updated: 2025/11/22 14:04:27 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief Creates an operator node and adds it to the parsing list with proper type assignment.
 * @param lst Pointer to the head of the parsing list.
 * @param operator_str The operator string to be added (e.g., ">>", "<<", "|", etc.).
 * @param parse_state Pointer to the parsing state structure (contains index and quote status).
 * @return void
 */
void	add_operator(t_token **lst, char *operator_str, t_lex *parse_state)
{
	t_token	*operator_node;

	operator_node = sh_lstnew(ft_strdup(operator_str), parse_state->quote);
	operator_node->quoted = parse_state->quote;
	sh_lstadd_back(lst, operator_node);
	parse_state->i += 2;
}

/**
 * @brief Handles the splitting of environment variable content into multiple tokens.
 * @param lst Pointer to the head of the parsing list.
 * @param new_node Pointer to the current node being processed.
 * @param splitted Array of strings resulting from splitting an environment variable.
 * @param parse_state Pointer to the parsing state structure (contains index and quote status).
 * @return void
 */
static void	handle_split_content(t_token **lst,
	t_token **new_node, char **splitted, t_lex *parse_state)
{
	int			i;
	t_token	*token_node;

	i = -1;
	if ((*new_node)->content && splitted[0])
	{
		(*new_node)->content = join_free_choose((*new_node)->content,
				splitted[0], 1);
		(*new_node)->quoted = parse_state->quote;
		sh_lstadd_back(lst, *new_node);
		*new_node = sh_lstnew(NULL, 0);
		i = 0;
	}
	while (splitted[++i])
	{
		token_node = sh_lstnew(ft_strdup(splitted[i]), 0);
		token_node->quoted = parse_state->quote;
		sh_lstadd_back(lst, token_node);
	}
	ft_free_array(splitted, 0);
}

/**
 * @brief Handles environment variable expansion ($ processing) during token parsing.
 * @param lst Pointer to the head of the parsing list.
 * @param new_node Pointer to the current node being processed.
 * @param input The input string being parsed.
 * @param parse_state Pointer to the parsing state structure (contains index and quote status).
 * @return void
 */
static void	handle_env_expansion(t_token **lst,
	t_token **new_node, char *input, t_lex *parse_state)
{
	char	*env_value;
	char	**split_tokens;

	if (var_exists(input + parse_state->i + 1))
	{
		env_value = get_variable(input + parse_state->i + 1);
		if (parse_state->quote == 2)
		{
			(*new_node)->content = join_free_choose((*new_node)->content, env_value, 1);
			(*new_node)->quoted = parse_state->quote;
		}
		else
		{
			split_tokens = ft_split(env_value, ' ');
			handle_split_content(lst, new_node, split_tokens, parse_state);
		}
		free(env_value);
	}
	parse_state->i = dollar_sign_lst(&((*new_node)->content), input, parse_state);
}

/**
 * @brief Handles regular character processing (non-dollar characters) during token parsing.
 * @param new_node Pointer to the current node being processed.
 * @param input The input string being parsed.
 * @param parse_state Pointer to the parsing state structure (contains index and quote status).
 * @return void
 */
static void	handle_non_dollar_char(t_token **new_node,
	char *input, t_lex *parse_state)
{
	if (((input[parse_state->i] == '\'' && parse_state->quote == 2)
			|| (input[parse_state->i] == '\"' && parse_state->quote == 1))
		|| (input[parse_state->i] != '\'' && input[parse_state->i] != '\"'
			&& input[parse_state->i] != '\n'))
	{
		(*new_node)->content = strjoin_char((*new_node)->content,
				input[parse_state->i], 1);
		if ((*new_node)->quoted == 0 && parse_state->quote != 0)
			(*new_node)->quoted = 1;
	}
	parse_state->i++;
}

/**
 * @brief Main token processing function that handles both environment expansion and regular characters.
 * @param lst Pointer to the head of the parsing list.
 * @param new_node Pointer to the current node being processed.
 * @param input The input string being parsed.
 * @param parse_state Pointer to the parsing state structure (contains index and quote status).
 * @return Pointer to the updated parsing state structure.
 */
t_lex	*process_token_lst(t_token **lst,
	t_token **new_node, char *input, t_lex *parse_state)
{
	if (!*new_node)
	{
		*new_node = sh_lstnew(NULL, parse_state->quote);
	}
	dollar_tokens(&((*new_node)->content), input, parse_state);
	if ((parse_state->quote == 0 || parse_state->quote == 2) && input[parse_state->i] == '$')
		handle_env_expansion(lst, new_node, input, parse_state);
	else
		handle_non_dollar_char(new_node, input, parse_state);
	return (parse_state);
}
