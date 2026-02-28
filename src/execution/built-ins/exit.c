/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:30:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:17:35 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

int	isnum(char *string)
{
	int	i;

	i = 0;
	if (!string || !string[0])
		return (0);
	if (string[i] == '-' || string[i] == '+')
		i++;
	if (!string[i])
		return (0);
	while (string[i])
	{
		if (!ft_isdigit(string[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	exiterror(char *arg)
{
	ft_putstr_fd("minishell: exit: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd(": numeric argument required\n", 2);
}

int	builtin_exit(char **args, int exitcode)
{
	int		code;
	long	tmp;

	ft_putstr_fd("exit\n", 2);
	if (!args[1])
		exit(exitcode);
	if (args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (1);
	}
	if (!isnum(args[1]))
	{
		exiterror(args[1]);
		exit(2);
	}
	tmp = ft_atoi(args[1]);
	code = (unsigned char)tmp;
	exit(code);
}
