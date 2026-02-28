/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 21:11:15 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:30:43 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	**pipesmaker(int cmdnum)
{
	int	**pipes;
	int	*singlepipe;
	int	i;

	i = 0;
	pipes = malloc(sizeof(int *) * cmdnum);
	if (!pipes)
		return (0);
	while (i < cmdnum)
	{
		singlepipe = malloc(sizeof(int) * 2);
		if (!singlepipe)
		{
			freepipes(pipes, i);
			return (0);
		}
		pipes[i] = singlepipe;
		if (pipe(pipes[i]) < 0)
		{
			freepipes(pipes, i + 1);
			return (0);
		}
		i++;
	}
	return (pipes);
}

void	pipeiteration(t_command *cmd_list, t_pipe_context commandconetent)
{
	int		i;
	pid_t	child;

	i = -1;
	while (++i < commandconetent.cmd_count)
	{
		child = fork();
		if (child < 0)
			return (close_all_fds(commandconetent.pipes, i));
		if (child == 0)
		{
			if (i == 0)
				first_cmd(&cmd_list[0], commandconetent);
			else if (i == commandconetent.cmd_count - 1)
				last_cmd(&cmd_list[i], commandconetent, i);
			else
				mid_cmd(&cmd_list[i], commandconetent, i);
			close_all_fds(commandconetent.pipes, commandconetent.cmd_count - 1);
			exit(1);
		}
	}
	close_all_fds(commandconetent.pipes, commandconetent.cmd_count - 1);
	while (waitpid(-1, NULL, 0) > 0)
		;
}
