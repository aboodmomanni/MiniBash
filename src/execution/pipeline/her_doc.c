/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   her_doc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 21:10:21 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:31:54 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	heredoc(char *del, char **argv, int *ac)
{
	int	tempfd;

	tempfd = open("/tmp/.pipex_heredoc", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (tempfd < 0)
	{
		perror("open temp file");
		exit(1);
	}
	read_heredoc(tempfd, del);
	close(tempfd);
	modifyargs(argv, ac);
}

void	modifyargs(char **argv, int *ac)
{
	int	i;

	argv[1] = "/tmp/.pipex_heredoc";
	i = 2;
	while (i < *ac - 1)
	{
		argv[i] = argv[i + 1];
		i++;
	}
	argv[*ac - 1] = NULL;
	(*ac)--;
}

void	read_heredoc(int tempfd, char *del)
{
	char	*line;
	size_t	len;

	while (1)
	{
		line = get_next_line(0);
		if (!line)
			break ;
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (ft_strncmp(line, del, ft_strlen(del) + 1) == 0)
		{
			free(line);
			break ;
		}
		write(tempfd, line, ft_strlen(line));
		write(tempfd, "\n", 1);
		free(line);
	}
}
