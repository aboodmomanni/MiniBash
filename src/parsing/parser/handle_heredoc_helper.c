/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc_helper.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 20:57:47 by kadas             #+#    #+#             */
/*   Updated: 2026/02/23 02:15:17 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

int	signal_handler(char **line)
{
	if (g_signals)
	{
		if (*line)
			free(*line);
		return (-1);
	}
	return (1);
}

int	heredoc_helper(int fd[2], int result)
{
	int	tty_fd;

	if (g_signals)
	{
		close(fd[0]);
		g_signals = 0;
		tty_fd = open("/dev/tty", O_RDONLY);
		if (tty_fd != STDIN_FILENO)
		{
			dup2(tty_fd, STDIN_FILENO);
			close(tty_fd);
		}
		return (-1);
	}
	if (result == -1)
	{
		close(fd[0]);
		return (-1);
	}
	return (1);
}
