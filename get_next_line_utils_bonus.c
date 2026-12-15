/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyuki <kyuki@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/11/17 20:54:51 by kyuki             #+#    #+#             */
/*   Updated: 2021/04/05 18:29:15 by kyuki            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	gnl_reserve(t_gnl_buffer *buf, size_t chunk)
{
	size_t	capacity;
	size_t	i;
	char	*data;

	if (chunk <= buf->capacity - buf->end)
		return (1);
	if (chunk >= (size_t)-1 - buf->end)
		return (0);
	capacity = buf->end + chunk;
	if (buf->capacity < (size_t)-1 / 2 && capacity < buf->capacity * 2)
		capacity = buf->capacity * 2;
	data = malloc(capacity);
	if (!data)
		return (0);
	i = 0;
	while (i < buf->end)
	{
		data[i] = buf->data[i];
		i++;
	}
	free(buf->data);
	buf->data = data;
	buf->capacity = capacity;
	return (1);
}
