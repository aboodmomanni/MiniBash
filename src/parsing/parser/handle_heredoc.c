/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 02:48:41 by kadas             #+#    #+#             */
/*   Updated: 2026/02/23 02:15:33 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

static void	sigint_handler(int sig)
{
	(void) sig;
	g_signals = 1;
	write(STDOUT_FILENO, "\n", 1);
	close(STDIN_FILENO);
}

static void	write_error(char *s)
{
	write(2,
		"warning: here-document delimited by end-of-file (wanted `",
		58);
	write(2, s, ft_strlen(s));
	write(2, "')\n", 3);
}

static int	write_input(char *s, int fd[2])
{
	char	*line;
	size_t	slen;

	slen = ft_strlen(s);
	while (1)
	{
		line = readline("> ");
		if (signal_handler(&line) == -1)
			return (-1);
		if (!line)
		{
			write_error(s);
			break ;
		}
		if (ft_strlen(line) == slen && !ft_strncmp(line, s, slen))
		{
			free(line);
			break ;
		}
		write(fd[1], line, ft_strlen(line));
		write(fd[1], "\n", 1);
		free(line);
	}
	close(fd[1]);
	return (0);
}

int	handle_heredoc(t_token **tmp)
{
	char	*s;
	int		fd[2];
	void	(*old_sigint)(int);
	int		result;

	(*tmp) = (*tmp)->next;
	if (!(*tmp) || (*tmp)->type != T_WORD)
		return (-1);
	if (pipe(fd) == -1)
		return (-1);
	s = ft_strdup((*tmp)->val);
	if (!s)
		return (-1);
	g_signals = 0;
	old_sigint = signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	result = write_input(s, fd);
	signal(SIGINT, old_sigint);
	free(s);
	if (heredoc_helper(fd, result) == -1)
		return (-1);
	return (fd[0]);
}
