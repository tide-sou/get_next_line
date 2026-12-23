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

static char	*read_line(int fd, char *stash, char *buff)
{
	int	bytes;

	bytes = 1;
	while (bytes > 0 && !new_line_in_stash(stash))
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes >= 0)
		{
			buff[bytes] = '\0';
			stash = add_to_stash(stash, buff);
			if (!stash)
				bytes = 0;
		}
	}
	if (bytes < 0)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*buff;
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	stash[fd] = read_line(fd, stash[fd], buff);
	free(buff);
	line = get_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = cut_stash(stash[fd], ft_strlen(line));
	return (line);
}
