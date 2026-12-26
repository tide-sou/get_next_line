/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 13:35:19 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/23 12:52:16 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	buff[FD_MAX][BUFFER_SIZE + 1];
	char		*stash;
	char		*line;
	int			i;
	int			j;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash = add_to_stash(NULL, buff[fd]);
	if (stash)
		stash = read_line(fd, stash, buff[fd]);
	line = get_line(stash);
	i = ft_strlen(line);
	j = 0;
	while (line && stash[i])
		buff[fd][j++] = stash[i++];
	buff[fd][j] = '\0';
	free(stash);
	return (line);
}
