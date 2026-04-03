/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strstrjoin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 16:29:20 by lahermaciel       #+#    #+#             */
/*   Updated: 2025/03/27 16:31:20 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"
char	**aux2(char **result, char **array, int i, int j)
{
	while (array[j])
	{
		result[i + j] = ft_strdup(array[j]);
		if (!result[i + j])
			return ((char **)ft_free_array(result, i));
		j++;
	}
	return (result);
}

char	**aux(char **result, char **array, char **arr2, int i)
{
	while (array[i])
	{
		result[i] = ft_strdup(array[i]);
		if (!result[i])
			return ((char **)ft_free_array(result, i));
		i++;
	}
	result = aux2(result, arr2, i, 0);
	return (result);
}

char	**ft_strarr_join(char **arr1, char **arr2)
{
	char	**result;
	int		total_len;

	if (!arr1 || !arr2)
		return (NULL);
	total_len = ft_arraylen(arr1) + ft_arraylen(arr2);
	result = ft_calloc((total_len + 1), sizeof(char *));
	if (!result)
		return (NULL);
	result = aux(result, arr1, arr2, 0);
	return (result);
}
