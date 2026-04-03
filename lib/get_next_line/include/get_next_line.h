/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@42.student.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/29 13:11:45 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/01/15 12:33:30 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include "../../libft/include/libft.h"
# include <stddef.h>

size_t	ft_nwllen(char *s);
char	*ft_strjoin_gnl(char *s1, char *s2);
int		organizer(char *buffer);
char	*get_next_line(int fd);

#endif
