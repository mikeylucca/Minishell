/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 15:13:08 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/10/21 16:34:28 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

/* ================================ INCLUDES ================================ */

# include <fcntl.h>
# include <limits.h>
# include <stdarg.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <unistd.h>

/* ================================ DEFINES ================================= */

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 45
# endif

/* ============================== STRUCTURES ============================== */

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;

/* ========================== CHARACTER FUNCTIONS ========================== */

int					ft_isalpha(int c);
int					ft_isdigit(int c);
int					ft_isalnum(int c);
int					ft_isascii(int c);
int					ft_isprint(int c);
int					ft_isspace(char c);
int					ft_toupper(int c);
int					ft_tolower(int c);

/* =========================== STRING FUNCTIONS ============================ */

size_t				ft_strlen(const char *str);
size_t				ft_strlcpy(char *dst, const char *src, size_t size);
size_t				ft_strlcat(char *dst, const char *src, size_t size);
char				*ft_strchr(const char *str, int c);
char				*ft_strrchr(const char *str, int c);
int					ft_strncmp(const char *s1, const char *s2, size_t n);
int					ft_strcmp(const char *s1, const char *s2);
char				*ft_strnstr(const char *haystack, const char *needle,
						size_t size);
char				*ft_strdup(const char *str);
char				*ft_strndup(char *str, int n);
char				*ft_substr(char const *s, unsigned int start, size_t len);
char				*ft_substr2(char const *s, unsigned int start, size_t len);
char				*ft_strjoin(char const *s1, char const *s2);
char				*ft_strjoin_gnl(char *s1, char *s2);
char				*ft_strtrim(char const *s1, char const *set);
char				**ft_split(char const *s, char c);
char				**ft_split2(char const *s, char c);
char				**ft_split3(char const *str, char *s, int i);
size_t				ft_strcspn(const char *str, const char *reject);
size_t				ft_strcspn2(const char *str, const char *reject);
size_t				ft_strspn(const char *str, const char *accept);
char				*substr_range(const char *str, int start, int end);
int					ft_charpos(const char *str, char c);
size_t				ft_nwllen(char *s);

/* =========================== MEMORY FUNCTIONS ============================ */

void				*ft_memset(void *ptr, int c, size_t size);
void				*ft_memcpy(void *dst, const void *src, size_t size);
void				*ft_memmove(void *destination, const void *source,
						size_t size);
void				ft_bzero(void *s, size_t size);
void				*ft_memchr(const void *s, int character, size_t size);
int					ft_memcmp(const void *s1, const void *s2, size_t size);
void				*ft_calloc(size_t elements, size_t size);
void				*calloc_exit(size_t count, size_t size);

/* ========================== CONVERSION FUNCTIONS ========================= */

int					ft_atoi(const char *str);
long				ft_atol(const char *nptr);
char				*ft_itoa(int n);

/* ======================== FUNCTION APPLICATION ========================== */

char				*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void				ft_striteri(char *s, void (*f)(unsigned int, char *));

/* ======================= FILE DESCRIPTOR FUNCTIONS ====================== */

void				ft_putchar_fd(char c, int fd);
void				ft_putstr_fd(char *s, int fd);
void				ft_putendl_fd(char *s, int fd);
void				ft_putnbr_fd(int n, int fd);

/* ========================== LINKED LIST FUNCTIONS ======================= */

t_list				*ft_lstnew(void *content);
void				ft_lstadd_front(t_list **lst, t_list *new_node);
void				ft_lstadd_back(t_list **lst, t_list *new_node);
t_list				*ft_lstlast(t_list *lst);
int					ft_lstsize(t_list *lst);
void				ft_lstdelone(t_list *lst, void (*del)(void *));
void				ft_lstclear(t_list **lst, void (*del)(void *));
void				ft_lstiter(t_list *lst, void (*f)(void *));
t_list				*ft_lstmap(t_list *lst, void *(*f)(void *),
						void (*del)(void *));

/* =========================== ARRAY FUNCTIONS ============================ */

int					ft_arraylen(char **strstr);
char				*ft_free_array(char **strstr, size_t len);
char				**ft_arraydup(char **array);
char				**ft_strarr_join(char **arr1, char **arr2);
char				**ft_strarr_join2(char **arr1, char **arr2, int k);
void   				ft_free_str_array(char **array);

/* ========================== UTILITY FUNCTIONS =========================== */

char				*join_free(char *str, char *append);
char				*join_free_both(char *str, char *append);
char 				*join_free_choose(char *str1, char *str2, int which);
int					error_status(char *str, char color, int ret);
int					recursive_power(int nb, int power);
long				ft_power(long base, long exp);
long				ft_div_mod(long left_value, long right_value,
						char *op, int *error);
char				*get_next_line(int fd);

/* ========================== FT_PRINTF FUNCTIONS ========================= */

int					ft_putstr(char *str);
int					ft_putnbr(long long int number);
int					ft_putnbr_u(unsigned long long int number);
int					ft_puthex(unsigned int number, char variable);
int					ft_putptr(unsigned long long ptr);
int					ft_format(va_list args, const char variable);
int					ft_printf(const char *str, ...);
int					ft_div_num_base(long int number, int base);
int					ft_putchar(int c);

/* ======================== FT_PRINTF FD FUNCTIONS ======================== */

int					ft_fdputstr(int fd, char *s);
int					ft_fdputchr(int fd, char s);
int					ft_fdputnbr(int fd, double nbr, char *base, double size);
int					fdputpoint(int fd, unsigned long long nbr, char *base,
						unsigned long long size);
int					ft_fdprintf(int fd, const char *format, ...);

/* ========================== INTERNAL FUNCTIONS ========================== */

int					ft_puthexadecimal(unsigned int nbr, const char format);
int					ft_putpointer(unsigned long long ptr);
int					ft_putunsigned(unsigned int number);
int					organizer(char *buffer);

#endif
 