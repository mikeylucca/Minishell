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

char	**aux2(char **result, char **arr2, int i, int j)
{
	while (arr2[j])
	{
		result[i + j] = ft_strdup(arr2[j]);
		if (!result[i + j])
			return ((char **)ft_free_array(result, i));
		i++;
		j++;
	}
	return (result);
}

char	**aux(char **result, char **arr1, char **arr2, int k)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (arr1[i])
	{
		if (i >= k && arr2[j])
		{
			result[i + j] = ft_strdup(arr2[j]);
			if (!result[i + j])
				break ;
			j++;
		}
		else
		{
			result[i + j] = ft_strdup(arr1[i]);
			if (!result[i + j])
				break ;
			i++;
		}
	}
	return (aux2(result, arr2, i, j));
}

char	**ft_strarr_join2(char **arr1, char **arr2, int k)
{
	char	**result;
	int		total_len;

	if (!arr1 || !arr2)
		return (NULL);
	total_len = ft_arraylen(arr1) + ft_arraylen(arr2);
	result = ft_calloc((total_len + 1), sizeof(char *));
	if (!result)
		return (NULL);
	result = aux(result, arr1, arr2, k);
	return (result);
}
