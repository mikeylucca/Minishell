/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strjoinchar.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:13:02 by misoares          #+#    #+#             */
/*   Updated: 2025/11/22 14:04:27 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/**
 * @brief Appends a single character to a string, optionally freeing the original string.
 *
 * @param str   The original string (can be NULL).
 * @param s2   The character to append.
 * @param flag If 1 or 3, frees s1 after joining.
 * @return     A new string with s2 appended to s1.
 */
char	*strjoin_char(char *str, char c, int flag)
{
	char	*sjoin;
	size_t	i;
	size_t	len;

	len = 0;
	if (str)
		len = ft_strlen(str);
	sjoin = ft_calloc((len + 2), sizeof(char));
	if (!sjoin)
		return (NULL);
	i = 0;
	if (str)
	{
		while (str[i])
		{
			sjoin[i] = str[i];
			i++;
		}
		if (flag == 1 || flag == 3)
			free(str);
	}
	if (c)
		sjoin[i] = c;
	return (sjoin);
}
