/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 23:33:30 by tide-sou          #+#    #+#             */
/*   Updated: 2026/12/23 12:38:45 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*add_to_stash(char *stash, char *buff)
{
	int		i;
	int		j;
	char	*new_stash;

	new_stash = malloc(ft_strlen(stash) + ft_strlen(buff) + 1);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	i = 0;
	while (stash && stash[i])
	{
		new_stash[i] = stash[i];
		i++;
	}
	j = 0;
	while (buff[j])
		new_stash[i++] = buff[j++];
	new_stash[i] = '\0';
	free(stash);
	return (new_stash);
}

int	new_line_in_stash(char *stash)
{
	int	i;

	i = 0;
	if (!stash)
		return (0);
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*get_line(char *stash)
{
	int		i;
	int		j;
	char	*ret;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	ret = malloc(i + 1);
	if (!ret)
		return (NULL);
	j = 0;
	while (j < i)
	{
		ret[j] = stash[j];
		j++;
	}
	ret[j] = '\0';
	return (ret);
}

char	*read_line(int fd, char *stash, char *buff)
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

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str && str[i])
		i++;
	return (i);
}
