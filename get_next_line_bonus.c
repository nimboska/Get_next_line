/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ochmurzy <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 14:09:15 by ochmurzy          #+#    #+#             */
/*   Updated: 2025/02/21 14:09:41 by ochmurzy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*join_free(char **all_lines, char *buffer)
{
	char	*temp;

	temp = ft_strjoin(*all_lines, buffer);
	if (!temp)
		return (NULL);
	free(*all_lines);
	*all_lines = temp;
	return (*all_lines);
}

char	*clean_buffer(char *all_lines)
{
	size_t	i;
	char	*tmp;

	i = 0;
	if (!all_lines)
		return (NULL);
	while (all_lines[i] != '\0' && all_lines[i] != '\n')
		i++;
	if (!all_lines[i])
	{
		free(all_lines);
		return (NULL);
	}
	tmp = ft_strdup(all_lines + i + 1);
	if (!tmp)
	{
		free(all_lines);
		return (NULL);
	}
	free(all_lines);
	return (tmp);
}

char	*clean_line(char *all_lines)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!all_lines || *all_lines == '\0')
		return (NULL);
	while (all_lines[i] != '\n' && all_lines[i] != '\0')
		i++;
	if (all_lines[i] == '\0')
		return (ft_strdup(all_lines));
	line = (char *)malloc(sizeof(char) * (i + 2));
	if (!line)
		return (NULL);
	i = 0;
	while (all_lines[i] && all_lines[i] != '\n')
	{
		line[i] = all_lines[i];
		i++;
	}
	line[i] = '\n';
	line[i + 1] = '\0';
	return (line);
}

char	*read_line(int fd, char *all_lines)
{
	int			value;
	char		*buffer;

	value = 1;
	buffer = (char *)malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (value > 0)
	{
		value = read(fd, buffer, BUFFER_SIZE);
		if (value == -1)
		{
			free(buffer);
			return (NULL);
		}
		buffer[value] = '\0';
		if (!all_lines)
			all_lines = ft_strdup("");
		all_lines = join_free(&all_lines, buffer);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free (buffer);
	return (all_lines);
}

char	*get_next_line(int fd)
{
	static char	*all_lines[OPEN_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	all_lines[fd] = read_line(fd, all_lines[fd]);
	if (!all_lines[fd] || *all_lines[fd] == '\0')
	{
		free(all_lines[fd]);
		all_lines[fd] = NULL;
		return (NULL);
	}
	line = clean_line(all_lines[fd]);
	if (!line)
		return (NULL);
	all_lines[fd] = clean_buffer(all_lines[fd]);
	return (line);
}
