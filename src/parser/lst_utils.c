/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:38:52 by misoares          #+#    #+#             */
/*   Updated: 2025/10/08 14:23:40 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief Calculates the number of elements in a linked list.
 *
 * This function counts the number of elements in the linked list pointed to by
 * 'lst'. It iterates through the list and increments a counter for each element
 * encountered.
 *
 * @param lst The first element of the linked list.
 * @return The number of elements in the linked list.
 */
int	sh_lstsize(t_token *lst)
{
	int	i;

	i = 0;
	while (lst)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}

/**
 * @brief Finds the last element of a linked list.
 *
 * This function traverses the linked list pointed to by 'lst' and returns a
 * pointer to the last element. If the input list is empty (NULL), the function
 * returns NULL.
 *
 * @param lst The first element of the linked list.
 * @return A pointer to the last element of the linked list, or NULL if the list
 * is empty.
 */
t_token	*sh_lstlast(t_token *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

/**
 * @brief Adds a new element to the end of a linked list.
 *
 * This function adds the given 'new' element to the end of the linked list
 * pointed to by 'lst'. If the 'lst' pointer is NULL, the 'lst' pointer will be
 * updated to point to the 'new' element.
 *
 * @param lst A pointer to a pointer to the first element of the linked list.
 * @param new The element to be added to the end of the linked list.
 */
void	sh_lstadd_back(t_token **lst, t_token *new)
{
	t_token	*temp;

	if (!new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	temp = sh_lstlast(*lst);
	temp->next = new;
}

/**
 * @brief Creates a new element for a linked list.
 *
 * This function creates a new element for a linked list with the provided
 * 'content'. The 'content' pointer is assigned to the element's content, and
 * the 'next' pointer is set to NULL.
 *
 * @param content The content to be assigned to the new element.
 * @return A pointer to the newly created element, or NULL if memory allocation
 * fails.
 */
t_token	*sh_lstnew(void *content, int quoted)
{
	t_token	*new_list;

	new_list = malloc(sizeof(t_token));
	if (!new_list)
		return (NULL);
	new_list->content = content;
	new_list->quoted = quoted;
	new_list->next = NULL;
	return (new_list);
}