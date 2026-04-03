/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_arraydup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: misoares <misoares@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/10/02 19:08:44 by misoares         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

char	**ft_arraydup(char **array)
{
	char	**result;
	int		len;
	int		i;

	if (!array)
		return (NULL);
	len = ft_arraylen(array);
	result = ft_calloc((len + 1), sizeof(char *));
	if (!result)
		return (NULL);
	i = 0;
	while (array[i])
	{
		result[i] = ft_strdup(array[i]);
		if (!result[i])
		{
			ft_free_array(result, i);
			return (NULL);
		}
		i++;
	}
	result[i] = NULL;
	return (result);
} 