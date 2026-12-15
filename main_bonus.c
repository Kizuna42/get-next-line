/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyuki <kyuki@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/11/17 20:54:55 by kyuki             #+#    #+#             */
/*   Updated: 2020/11/17 20:54:56 by kyuki            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	show_next(int *fd, int input)
{
	char	*line;
	int		status;

	if (*fd == -1)
		return (0);
	status = get_next_line(*fd, &line);
	if (status < 0)
		fprintf(stderr, "Cannot read input %d\n", input);
	else
		printf("%d|%d|%s\n", input, status, line);
	free(line);
	if (status <= 0)
	{
		close(*fd);
		*fd = -1;
	}
	return (status);
}

int	main(int argc, char **argv)
{
	int	first;
	int	second;
	int	failed;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s file1 file2\n", argv[0]);
		return (1);
	}
	first = open(argv[1], O_RDONLY);
	second = open(argv[2], O_RDONLY);
	failed = (first == -1 || second == -1);
	if (failed)
		fprintf(stderr, "Could not open both inputs\n");
	while (!failed && (first != -1 || second != -1))
		failed = (show_next(&first, 1) < 0 || show_next(&second, 2) < 0);
	if (first != -1)
		close(first);
	if (second != -1)
		close(second);
	return (failed);
}
