/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 17:55:13 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 02:13:29 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

static void	printargs(char **args, int fd)
{
	int	i;

	i = 0;
	while (args[i])
	{
		ft_putstr_fd(args[i], fd);
		if (args[i + 1])
			ft_putstr_fd(" ", fd);
		i++;
	}
	return ;
}

static int	is_n_flag(char *str)
{
	int	i;

	i = 1;
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	echo(char **args, int fd)
{
	int	i;
	int	flag;

	flag = 0;
	i = 1;
	while (args[i] && args[i][0] == '-' && args[i][1] == 'n')
	{
		if (is_n_flag(args[i]))
			flag = 1;
		else
			break ;
		i++;
	}
	if (flag)
		printargs(args + i, fd);
	else
	{
		printargs(args + i, fd);
		ft_putchar_fd('\n', fd);
	}
	return (0);
}
