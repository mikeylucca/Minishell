/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 12:08:21 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/01/15 00:00:00 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	ft_printargs(char **s);
int	ft_printargsn(char **s);
int	ft_printargsc(char **s);
int	ft_printargscn(char **s);

int	ft_format(va_list args, const char variable)
{
	if (variable == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (variable == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (variable == 'a')
		return (ft_printargs(va_arg(args, char **)));
	else if (variable == 'A')
		return (ft_printargsc(va_arg(args, char **)));
	else if (variable == 't')
		return (ft_printargsn(va_arg(args, char **)));
	else if (variable == 'T')
		return (ft_printargscn(va_arg(args, char **)));
	else if (variable == 'd' || variable == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (variable == 'u')
		return (ft_putnbr_u(va_arg(args, unsigned int)));
	else if (variable == 'x' || variable == 'X')
		return (ft_puthex(va_arg(args, unsigned int), variable));
	else if (variable == 'p')
		return (ft_putptr(va_arg(args, unsigned long)));
	else if (variable == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *str, ...)
{
	int		i;
	int		print_len;
	va_list	args;

	if (!str)
		return (-1);
	i = 0;
	print_len = 0;
	va_start(args, str);
	while (str[i])
	{
		if (str[i] == '%')
		{
			print_len += ft_format(args, str[i + 1]);
			i++;
		}
		else
			print_len += write(1, &str[i], 1);
		i++;
	}
	va_end(args);
	return (print_len);
}
