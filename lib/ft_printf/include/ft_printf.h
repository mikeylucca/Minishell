/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@42.student.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 12:06:31 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/01/15 12:35:29 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "libft.h"
# include <stdarg.h>
# include <unistd.h>

int	ft_putstr(char *str);
int	ft_putnbr(long long int number);
int	ft_putnbr_u(unsigned long long int number);
int	ft_puthex(unsigned int number, char variable);
int	ft_putptr(unsigned long long ptr);
int	ft_format(va_list args, const char variable);
int	ft_printf(const char *str, ...);
int	ft_div_num_base(long int number, int base);
int	ft_putchar(int c);

// FD_PRINTF
int	ft_fdputstr(int fd, char *s);
int	ft_fdputchr(int fd, char s);
int	ft_fdputnbr(int fd, double nbr, char *base, double size);
int	fdputpoint(int fd, unsigned long long nbr, char *base,
		unsigned long long size);
int	ft_fdprintf(int fd, const char *format, ...);

#endif
