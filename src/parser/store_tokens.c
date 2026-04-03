/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   store_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:15:31 by misoares          #+#    #+#             */
/*   Updated: 2025/11/24 22:51:24 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief Deletes a single element from a linked list.
 *
 * This function deletes the given list element 'lst' by freeing the memory
 * allocated for its content using the provided 'del' function and then
 * deallocating the memory for the element itself.
 *
 * @param lst The element to be deleted.
 * @param del A function pointer that takes a pointer to an element's content
 * and frees its memory.
 */
void	sh_lstdelone(t_token *lst, void (*del)(void*))
{
	if (!lst)
		return ;
	del(lst->content);
	free(lst);
}

/**
 * @brief Clears a linked list and frees its memory.
 *
 * This function clears the linked list pointed to by 'lst' by deallocating
 * memory for each element and its associated content using the provided 'del'
 * function. The 'del' function should be capable of freeing the memory of a
 * single list element. After clearing the list, the 'lst' pointer is set to
 * NULL.
 *
 * @param lst A pointer to a pointer to the first element of the linked list.
 * @param del A function pointer that takes a pointer to an element's content
 * and frees its memory.
 */
void	sh_lstclear(t_token **lst, void (*del)(void*))
{
	t_token	*temp;

	if (!*lst)
		return ;
	while (*lst)
	{
		temp = (*lst)->next;
		sh_lstdelone(*lst, del);
		*lst = temp;
	}
	*lst = NULL;
}

/**
 * @brief Stores the parsed tokens from a linked list into the main shell structure arrays.
 *
 * This function takes a linked list of parsed tokens (t_token) and copies their content,
 * quote status, and type into the main shell structure's arrays: input, quoted, and type.
 *
 * - Allocates memory for each array based on the number of tokens.
 * - For each node in the list:
 *   - Copies the token string to shell()->input.
 *   - Copies the quoted status to shell()->quoted.
 *   - Determines the type (DEFAULT, BUILTIN, OPERATORS) by calling set_type(i),
 *     which checks the token string and quoted status at index i and returns the appropriate enum value.
 * - After storing all tokens, clears the linked list to free memory.
 *
 * @param lst Pointer to the head of the linked list of parsed tokens.
 * @param i Starting index for storing tokens (usually 0).
 * @details
 * The type is set by set_type(i), which uses the string at shell()->input[i] and quoted status
 * to determine if the token is an operator, builtin, or default command/argument. This allows
 * the shell to later process each token according to its type.
 */
void	store_tokens(t_token *lst, size_t i)
{
	t_token	*head;
	size_t	len;

	head = lst;
	len = sh_lstsize(lst);
	shell()->input = ft_calloc(len + 1, sizeof(char *));
	if (!shell()->input)
	{
		sh_lstclear(&head, free);
		return ;
	}
	shell()->quoted = ft_calloc(len + 1, sizeof(int));
	if (!shell()->quoted)
	{
		ft_free_str_array(shell()->input);
		shell()->input = NULL;
		sh_lstclear(&head, free);
		return ;
	}
	shell()->type = ft_calloc(len + 1, sizeof(t_type));
	if (!shell()->type)
	{
		free(shell()->quoted);
		shell()->quoted = NULL;
		ft_free_str_array(shell()->input);
		shell()->input = NULL;
		sh_lstclear(&head, free);
		return ;
	}
	i = 0;
	while (lst)
	{
		if (!lst->content)
		{
			lst = lst->next;
			continue;
		}
		shell()->input[i] = ft_strdup(lst->content);
		if (!shell()->input[i])
		{
			sh_lstclear(&head, free);
			cleanup_resources();
			return ;
		}
		shell()->quoted[i] = lst->quoted;
		shell()->type[i] = set_type(i);
		i++;
		lst = lst->next;
	}
	sh_lstclear(&head, free);
}
