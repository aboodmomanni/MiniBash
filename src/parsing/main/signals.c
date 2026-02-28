/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 20:29:44 by kadas             #+#    #+#             */
/*   Updated: 2026/02/23 02:26:34 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int	g_signals = 0;

static void	sig_int_handler(int sig)
{
	(void) sig;
	g_signals = 1;
	write(STDOUT_FILENO, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	main_signals(void)
{
	signal(SIGINT, sig_int_handler);
	signal(SIGQUIT, SIG_IGN);
}

static void	sig_int_exec_handler(int sig)
{
	(void) sig;
	g_signals = 1;
	write(STDOUT_FILENO, "\n", 1);
	rl_replace_line("", 0);
}

void	exec_signals(void)
{
	signal(SIGINT, sig_int_exec_handler);
	signal(SIGQUIT, SIG_IGN);
}

int	argc_argv_check(int argc, char **argv)
{
	(void) argv;
	if (argc != 1)
		exit (write(1, "invalid number of arguments\n", 29));
	return (1);
}
