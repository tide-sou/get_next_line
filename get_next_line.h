/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 13:36:41 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/22 17:53:41 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

char	*get_next_line(int fd);
char	*add_to_stash(char *stash, char *buff);
int		new_line_in_stash(char *stash);
char	*read_line(int fd, char *stash, char *buff);
char	*get_line(char *stash);
size_t	ft_strlen(const char *str);

#endif