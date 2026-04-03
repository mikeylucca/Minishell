/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   append_to_array.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 10:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/15 10:13:27 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static size_t	get_array_size(char **array, size_t arraylen)
{
	if (arraylen > 0)
		return (arraylen);
	if (!array)
		return (0);
	return (ft_arraylen(array));
}

static char	*duplicate_string(char *str, int should_free)
{
	char	*result;

	if (!str)
		return (NULL);
	result = ft_strdup(str);
	if (should_free)
		free(str);
	return (result);
}

/**
 * @brief Appends a string to an array of strings
 *
 * @param array - the original array (can be NULL)
 * @param arraylen - length of array (0 to auto-calculate)
 * @param str - string to append
 * @param flag - memory management flag:
 *               0: don't free anything
 *               1: free array after copying
 *               2: free str after copying
 *               3: free both array and str after copying
 * @return new array with appended string, or NULL on failure
 */
char	**append_to_array(char **array, size_t arraylen, char *str, int flag)
{
	char	**new_array;
	size_t	i;
	size_t	len;

	len = get_array_size(array, arraylen);
	new_array = ft_calloc(len + 2, sizeof(char *));
	if (!new_array)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new_array[i] = ft_strdup(array[i]);
		if (!new_array[i])
		{
			ft_free_array(new_array, 0);
			return (NULL);
		}
		i++;
	}
	new_array[i] = duplicate_string(str, flag == 2 || flag == 3);
	if (flag == 1 || flag == 3)
		ft_free_array(array, 0);
	return (new_array);
}

