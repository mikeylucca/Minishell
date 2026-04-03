/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_output.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/07/26 14:43:44 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	ft_printargs(char **s)
{
	size_t	i;
	size_t	cont;

	if (!s)
		return (ft_putstr("(null)"));
	cont = -1;
	i = 0;
	while (s[++cont])
	{
		i += ft_putstr(s[cont]);
		i += write (1, " ", 1);
	}
	return (i);
}

int	ft_printargsn(char **s)
{
	size_t	i;
	size_t	cont;

	if (!s)
		return (ft_putstr("(null)"));
	cont = -1;
	i = 0;
	while (s[++cont])
	{
		i += ft_putstr(s[cont]);
		i += ft_putstr("\n\n");
	}
	return (i);
}

int	ft_printargsc(char **s)
{
	size_t	i;
	size_t	cont;

	if (!s)
		return (ft_putstr("(null)"));
	cont = -1;
	i = 0;
	i += write (1, "[", 1);
	while (s[++cont])
	{
		if (cont != 0)
			i += ft_putstr(", ");
		i += ft_putstr(s[cont]);
	}
	i += write (1, "]", 1);
	return (i);
}

int	ft_printargscn(char **s)
{
	size_t	i;
	size_t	cont;

	if (!s)
		return (write (1, "(NULL)", 6));
	cont = -1;
	i = 0;
	while (s[++cont])
	{
		i += write (1, "[", 1);
		i += ft_putnbr(cont);
		i += ft_putstr("] = [");
		i += ft_putstr(s[cont]);
		i += ft_putstr("]\n");
	}
	return (i);
} 