/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/10 11:58:19 by lualbuqu          #+#    #+#             */
/*   Updated: 2024/12/15 15:13:42 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"
void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	idx;
	size_t	idx_n;

	if (!dest && !src)
		return (dest);
	if (src < dest)
	{
		idx_n = n;
		while (idx_n > 0)
		{
			idx_n--;
			((unsigned char *)dest)[idx_n] = ((unsigned char *)src)[idx_n];
		}
	}
	else
	{
		idx = 0;
		while (idx < n)
		{
			((unsigned char *)dest)[idx] = ((unsigned char *)src)[idx];
			idx++;
		}
	}
	return (dest);
}

/* int main()
{
  char source[] = "THIS IS THE NEW STRING";
  char destination[] = "THIS IS THE OLD STRING";
  int size = ft_strlen(source);

  printf("BEFORE MEMMOVE:\n\nSOURCE IS:
		%s\nDESTINATION IS: %s\nSIZE IS: %i\n",
	source, destination, size);

  ft_memmove(destination, source, size);
  printf("\nAFTER MEMMOVE:\n\nDESTINATION IS: %s\n",
		destination);

  return (0);
} */
