/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 07:48:01 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/01 08:44:52 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	main(void)
{
#include <stdio.h>

	int fd;
	char *line;
	int	fd2;
	int fd3;

	fd = open("test1.txt", O_RDONLY);
	fd2 = open("test2.txt", O_RDONLY);
	fd3 = open("test3.txt", O_RDONLY);
	while ((line = get_next_line_bonus(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	line = NULL;
	printf("\n");
	while ((line = get_next_line_bonus(fd2)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	line = NULL;
	printf("\n");
	while ((line = get_next_line_bonus(fd3)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}