/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_sh_list_aux.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:20:51 by misoares          #+#    #+#             */
/*   Updated: 2025/12/18 16:45:13 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	handle_split(t_token **lst, t_token **newNode, char **split, t_lex *pState)
{
	int i;
	t_token *tmp;

	tmp = NULL;
	i = -1;
	if ((*newNode)->content && split[0])
	{
		(*newNode)->content = join_free_choose((*newNode)->content, split[0], 1);
		(*newNode)->quoted = pState->quote;
		sh_lstadd_back(lst, *newNode);
		*newNode = sh_lstnew(NULL, 0);
		i = 0;
	}
	while (split[++i])
	{
		tmp = sh_lstnew(ft_strdup(split[i]), 0);
		tmp->quoted = pState->quote;
		sh_lstadd_back(lst, tmp);
	}
	ft_free_array(split, 0);
}

static void	var_expansion(t_token **lst, t_token **newNode, char *input, t_lex *pState)
{
	char *value;
	char **split;
	int var_len;
	char *var_name;

	var_len = word_size(input + pState->i + 1);
	if (var_len > 0)
	{
		var_name = ft_substr(input, pState->i + 1, var_len);
		if (var_name && var_exists(var_name) == true)
		{
			value = get_variable(var_name);
			if (pState->quote == 2)
			{
				(*newNode)->content = join_free_choose((*newNode)->content, value, 1);
				(*newNode)->quoted = pState->quote;
			}
			else
			{
				split = ft_split(value, ' ');
				handle_split(lst, newNode, split, pState);
			}
			free(value);
			pState->i += var_len + 1;
		}
		else
		{
			(*newNode)->content = strjoin_char((*newNode)->content, '$', 1);
			pState->i++;
		}
		if (var_name)
			free(var_name);
	}
	else
	{
		(*newNode)->content = strjoin_char((*newNode)->content, '$', 1);
		pState->i++;
	}
}

static void	append_token_char(t_token **newNode, char *input, t_lex *pState)
{
	if (((input[pState->i] == '\'' && pState->quote == 2)
			|| (input[pState->i] == '\"' && pState->quote == 1))
		|| (input[pState->i] != '\'' && input[pState->i] != '\"'
			&& input[pState->i] != '\n'))
	{
		(*newNode)->content = strjoin_char((*newNode)->content, input[pState->i], 1);
		if ((*newNode)->quoted == 0 && pState->quote != 0)
			(*newNode)->quoted = 1;
	}
	pState->i++;
}

void	dollar_tokens(char **content, char *input, t_lex *pState)
{
	char *str;

	str = NULL;
	if ((pState->quote == 0 || pState->quote == 2) && ft_strncmp("$?", input + pState->i, 2) == 0)
	{
		*content = join_free_choose(*content, ft_itoa(shell()->exit_status), 3);
		pState->i += 2;
	}
	else if ((pState->quote == 0 || pState->quote == 2) && ft_strncmp("$_", input + pState->i, 2) == 0)
	{
		str = get_variable("_");
		if (str)
			*content = join_free_choose(*content, str, 3);
		pState->i += 2;
	}
}

t_lex	*tokenize_next(t_token **lst, t_token **newNode, char *input, t_lex *pState)
{
	if (!*newNode)
	{
		*newNode = sh_lstnew(NULL, pState->quote);
	}
	dollar_tokens(&((*newNode)->content), input, pState);
	if ((pState->quote == 0 || pState->quote == 2) && input[pState->i] == '$')
	{
		var_expansion(lst, newNode, input, pState);
	}
	else
	{
		append_token_char(newNode, input, pState);
	}
	return (pState);
}
