/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_status.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 13:30:50 by lualbuqu          #+#    #+#             */
/*   Updated: 2024/12/15 12:44:11 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"
int	error_status(char *str, char color, int ret)
{
	if (!str)
	{
		ft_printf("\033[31mIncorrect usage.\nerror_status(<string>, <color (R,\
			Y, G or B)>)");
		return (1);
	}
	if (color == 'R' || color == 'r')
		ft_printf("\033[31m%s\n", str);
	else if (color == 'Y' || color == 'y')
		ft_printf("\033[33m%s\n", str);
	else if (color == 'G' || color == 'g')
		ft_printf("\033[32m%s\n", str);
	else if (color == 'B' || color == 'b')
		ft_printf("\033[36m%s\n", str);
	else
		ft_printf("\033[31mIncorrect usage.\nerror_status(<string>, <color (R,\
			Y, G or B)>)");
	return (ret);
}
