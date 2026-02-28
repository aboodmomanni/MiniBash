/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipelineutils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 19:25:01 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 18:11:48 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	closd_write_read_end(int **pipes, int pipesnum)
{
	int	i;

	i = 0;
	while (i < pipesnum)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
	return ;
}

void	close_all_fds(int **pipes, int pipesnum)
{
	int	i;

	i = 0;
	while (i < pipesnum)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
	freepipes(pipes, pipesnum);
	return ;
}

int	freepipes(int **pipes, int pos)
{
	int	i;

	i = 0;
	while (i < pos)
	{
		free(pipes[i]);
		i++;
	}
	free(pipes);
	return (0);
}

int	avlength(char **av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		i++;
	}
	return (i);
}
