/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 11:10:35 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/01/19 11:34:47 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"

char	*join_free(char *str, char *append)
{
	char	*str_aux;

	if (!append)
		return (str);
	if (!str)
	{
		str_aux = ft_strjoin("", append);
		return (str_aux);
	}
	str_aux = ft_strjoin(str, append);
	free(str);
	return (str_aux);
}

char	*join_free_both(char *str, char *append)
{
	char	*str_aux;

	if (!append)
		str_aux = ft_strdup(str);
	else if (!str)
		str_aux = ft_strdup(append);
	else
		str_aux = ft_strjoin(str, append);
	if (str)
		free(str);
	if (append)
		free(append);
	return (str_aux);
}
