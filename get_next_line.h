/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jzampier <jzampier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 19:54:20 by jzampier          #+#    #+#             */
/*   Updated: 2026/08/15 04:49:59 by jzampier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char		*get_next_line(int fd);
char		*append_buffer(char *buffer, char *internal_buffer);
static char	*read_file(int fd, char *buffer);
char		*extract_line(char *buffer);
char		*get_rest(char *buffer);
int			ft_strlen(char const *str);
char		*ft_strchr(const char *s, int c);
char		*ft_strjoin(char const *s1, char const *s2);
void		*ft_bzero(void *s, size_t n);
void		*ft_calloc(size_t num, size_t size);

#endif