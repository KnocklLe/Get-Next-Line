/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 07:48:01 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/02 08:45:01 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int	main(int argc, char **argv)
{
	{
		int fd[argc - 1];
		char *line;
		int i;
		int active;

		if (argc < 2)
			return (printf("Usage: ./test file1 file2 ...\n"), 1);
		i = 0;
		while (i < argc - 1)
		{
			fd[i] = open(argv[i + 1], O_RDONLY);
			if (fd[i] < 0)
				return (perror(argv[i + 1]), 1);
			i++;
		}
		active = argc - 1;
		while (active > 0)
		{
			i = 0;
			while (i < argc - 1)
			{
				if (fd[i] >= 0)
				{
					line = get_next_line(fd[i]);
					if (line)
					{
						printf("FD %d | %s", fd[i], line);
						free(line);
					}
					else
					{
						close(fd[i]);
						fd[i] = -1;
						active--;
						printf("FD %d | FIN DU FICHIER\n", i);
					}
				}
				i++;
			}
		}
	}

	{
		int fd;
		char *line;
		int i;

		if (argc != 2)
			return (printf("Usage: ./test fichier\n"), 1);
		fd = open(argv[1], O_RDONLY);
		if (fd < 0)
			return (perror("open"), 1);
		i = 1;
		while (1)
		{
			line = get_next_line(fd);
			if (!line)
				break ;
			printf("Ligne %d : %s", i, line);
			free(line);
			i++;
		}
		close(fd);
		printf("\nFin de lecture. Total : %d lignes.\n", i - 1);
	}
	return (0);
}