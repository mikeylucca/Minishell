/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hex_output.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/07/26 14:43:26 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	ft_puthex(unsigned int number, char variable)
{
	unsigned int	len;

	len = ft_div_num_base(number, 16);
	if (number == 0)
		return (ft_putchar('0'));
	if (number >= 16)
	{
		ft_puthex(number / 16, variable);
		ft_puthex(number % 16, variable);
	}
	else
	{
		if (number <= 9)
			ft_putchar(number + '0');
		else
		{
			if (variable == 'x')
				ft_putchar(number - 10 + 'a');
			else if (variable == 'X')
				ft_putchar(number - 10 + 'A');
		}
	}
	return (len);
}

static void	ft_ptr(uintptr_t num)
{
	if (num >= 16)
	{
		ft_ptr(num / 16);
		ft_ptr(num % 16);
	}
	else
	{
		if (num <= 9)
			ft_putchar(num + '0');
		else
			ft_putchar(num - 10 + 'a');
	}
}

int	ft_putptr(unsigned long long ptr)
{
	int	len;

	len = 0;
	if (ptr == 0)
		len += ft_putstr("(nil)");
	else
	{
		len += ft_putstr("0x");
		ft_ptr(ptr);
		len += ft_div_num_base(ptr, 16);
	}
	return (len);
} 