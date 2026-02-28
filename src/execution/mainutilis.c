/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mainutilis.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 17:20:32 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:36:53 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/builtins.h"
#include "includes/pipex.h"

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	else if (ft_strcmp(cmd, "echo"))
		return (1);
	else if (ft_strcmp(cmd, "cd"))
		return (1);
	else if (ft_strcmp(cmd, "pwd"))
		return (1);
	else if (ft_strcmp(cmd, "export"))
		return (1);
	else if (ft_strcmp(cmd, "unset"))
		return (1);
	else if (ft_strcmp(cmd, "env"))
		return (1);
	else if (ft_strcmp(cmd, "exit"))
		return (1);
	return (0);
}

int	execute_builtin(t_env **envp, int fd, char **args, int *code)
{
	if (!args || !args[0])
		return (1);
	else if (ft_strcmp(args[0], "echo"))
		return (echo(args, fd));
	else if (ft_strcmp(args[0], "cd"))
		return (changedirictory(args, envp));
	else if (ft_strcmp(args[0], "pwd"))
		return (pwd(fd));
	else if (ft_strcmp(args[0], "export"))
		return (export(args, envp, fd));
	else if (ft_strcmp(args[0], "unset"))
		return (unset(args, envp));
	else if (ft_strcmp(args[0], "env"))
		return (env(*envp, fd));
	else if (ft_strcmp(args[0], "exit"))
		return (builtin_exit(args, *code));
	return (1);
}
