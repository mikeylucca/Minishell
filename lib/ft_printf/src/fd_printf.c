/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/07/26 14:44:01 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	ft_fdprintaux(int fd, const char format, va_list args)
{
	if (format == 'c')
		return (ft_fdputchr(fd, va_arg(args, int)));
	if (format == 's')
		return (ft_fdputstr(fd, va_arg(args, char *)));
	if (format == 'i' || format == 'd')
		return (ft_fdputnbr(fd, va_arg(args, int), "0123456789", 10));
	if (format == 'u')
		return (ft_fdputnbr(fd, va_arg(args, unsigned int), "0123456789", 10));
	if (format == 'X')
		return (ft_fdputnbr(fd, va_arg(args, unsigned int), "0123456789ABCDEF",
				16));
	if (format == 'x')
		return (ft_fdputnbr(fd, va_arg(args, unsigned int), "0123456789abcdef",
				16));
	if (format == 'p')
		return (fdputpoint(fd, va_arg(args, unsigned long long),
				"0123456789abcdef", 1));
	return (0);
}

int	ft_fdprintf(int fd, const char *format, ...)
{
	size_t	i;
	size_t	cont;
	va_list	args;

	if (!format)
		return (0);
	i = 0;
	cont = -1;
	va_start(args, format);
	while (format[++cont])
	{
		if (format[cont] == '%')
		{
			if (format[cont + 1] != '%')
				i += ft_fdprintaux(fd, format[cont + 1], args);
			else
				i += write(fd, &format[cont], 1);
			cont++;
		}
		else
			i += write(fd, &format[cont], 1);
	}
	va_end(args);
	return (i);
} 