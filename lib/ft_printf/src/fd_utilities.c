/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_utilities.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 00:00:00 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/07/26 14:44:16 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	ft_fdputchr(int fd, char s)
{
	return (write(fd, &s, 1));
}

int	ft_fdputstr(int fd, char *s)
{
	size_t	i;

	if (!s)
		return (write(fd, "(null)", 6));
	i = -1;
	while (s[++i] != '\0')
		write(fd, &s[i], 1);
	return (i);
}

int	ft_fdputnbr(int fd, double nbr, char *base, double size)
{
	int	cont;

	cont = 0;
	if (nbr < 0)
	{
		cont += write(fd, "-", 1);
		nbr = -nbr;
	}
	if (nbr >= size)
		cont += ft_fdputnbr(fd, nbr / size, base, size);
	cont += write(fd, &base[((unsigned long)nbr) % ((unsigned long)size)], 1);
	return (cont);
}

int	fdputpoint(int fd, unsigned long long nbr, char *base,
		unsigned long long size)
{
	int	cont;

	cont = 0;
	if (size != 16)
	{
		if (!nbr)
			return (write(fd, "(nil)", 5));
		size = 16;
		write(fd, "0x", 2);
		cont = 2;
	}
	if (nbr >= size)
		cont += fdputpoint(fd, nbr / size, base, size);
	cont += write(fd, &base[(nbr) % (size)], 1);
	return (cont);
} 