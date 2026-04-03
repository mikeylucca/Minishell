/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strndup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 11:44:25 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/03/18 20:27:12 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

char	*ft_strndup(char *str, int n)
{
	int		i;
	char	*result;

	i = -1;
	if (!str || n <= 0)
		return (NULL);
	result = ft_calloc((ft_strlen(str) + 1), sizeof(char));
	while (++i < n && str[i])
		result[i] = str[i];
	return (result);
}

/* int main()
{
  char *str = "String to dup";
  char *result = ft_strndup(str, 8);
  printf("OG: %s\nRES: %s\nNUM: %i\n", str, result, (int)ft_strlen(result));
  return 0;
} */