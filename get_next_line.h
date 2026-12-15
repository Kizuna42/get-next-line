/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyuki <kyuki@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/11/17 20:54:40 by kyuki             #+#    #+#             */
/*   Updated: 2021/04/05 17:18:22 by kyuki            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define READ 1
# define READ_EOF 0
# define READ_ERROR -1

typedef struct s_gnl_buffer
{
	char	*data;
	size_t	start;
	size_t	end;
	size_t	capacity;
}	t_gnl_buffer;

int			get_next_line(const int fd, char **line);
int			gnl_reserve(t_gnl_buffer *buf, size_t chunk);

#endif
