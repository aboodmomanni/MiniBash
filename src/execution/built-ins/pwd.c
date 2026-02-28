/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 17:18:01 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:25:06 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

int	pwd(int fd)
{
	char	path[MAXPATH];

	if (!getcwd(path, MAXPATH))
	{
		return (errorm(
				"minishell: pwd: error retrieving current directory", 1));
	}
	ft_putstr_fd(path, fd);
	ft_putchar_fd('\n', fd);
	return (0);
}
