/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 13:35:19 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/26 00:37:35 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buff[BUFFER_SIZE + 1];
	char		*stash;
	char		*line;
	int			i;
	int			j;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = add_to_stash(NULL, buff);
	if (stash)
		stash = read_line(fd, stash, buff);
	line = get_line(stash);
	i = ft_strlen(line);
	j = 0;
	while (line && stash[i])
		buff[j++] = stash[i++];
	buff[j] = '\0';
	free(stash);
	return (line);
}
