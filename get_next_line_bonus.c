/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyuki <kyuki@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/11/28 01:57:15 by kyuki             #+#    #+#             */
/*   Updated: 2021/04/06 10:06:19 by kyuki            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static void	compact(t_gnl_buffer *buf, size_t len)
{
	size_t	i;

	if (!buf->start)
		return ;
	i = 0;
	while (i < len)
	{
		buf->data[i] = buf->data[buf->start + i];
		i++;
	}
	buf->start = 0;
	buf->end = len;
}

static int	find_line(int fd, t_gnl_buffer *buf, size_t *len)
{
	ssize_t	n;

	*len = 0;
	while (1)
	{
		while (buf->start + *len < buf->end)
		{
			if (buf->data[buf->start + *len] == '\n')
				return (READ);
			(*len)++;
		}
		compact(buf, *len);
		if (!gnl_reserve(buf, BUFFER_SIZE))
			return (READ_ERROR);
		n = read(fd, buf->data + buf->end, (size_t)BUFFER_SIZE);
		if (n <= 0)
			return ((int)n);
		buf->end += n;
	}
}

static int	next_line(int fd, t_gnl_buffer *buf, char **line)
{
	size_t	len;
	size_t	i;
	int		status;

	status = find_line(fd, buf, &len);
	if (status != READ_ERROR)
		*line = malloc(len + 1);
	if (!*line)
		status = READ_ERROR;
	else
	{
		i = 0;
		while (i < len)
			(*line)[i++] = buf->data[buf->start++];
		(*line)[len] = '\0';
		if (status == READ)
			buf->start++;
	}
	if (status != READ || buf->start == buf->end)
	{
		free(buf->data);
		*buf = (t_gnl_buffer){0};
	}
	return (status);
}

int	get_next_line(const int fd, char **line)
{
	static t_gnl_buffer	buffer[MAX_FD];

	if (!line)
		return (READ_ERROR);
	*line = NULL;
	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (READ_ERROR);
	return (next_line(fd, &buffer[fd], line));
}
