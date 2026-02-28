/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   singliecommand.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 00:00:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:30:41 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"
#include "../includes/builtins.h"
#include <sys/wait.h>

static void	childprocess(char *cmd, char **env, int input_fd, int output_fd)
{
	if (input_fd > STDIN_FILENO)
	{
		if (dup2(input_fd, STDIN_FILENO) < 0)
			error();
		close(input_fd);
	}
	if (output_fd > STDOUT_FILENO)
	{
		if (dup2(output_fd, STDOUT_FILENO) < 0)
			error();
		close(output_fd);
	}
	execute_command(cmd, env);
}

static int	parentswaiting(pid_t child)
{
	int	status;

	waitpid(child, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

static int	forking(char *cmd, char **env, int input_fd, int output_fd)
{
	pid_t	child;

	child = fork();
	if (child < 0)
	{
		perror("fork");
		return (1);
	}
	if (child == 0)
		childprocess(cmd, env, input_fd, output_fd);
	return (parentswaiting(child));
}

int	checkandexecute(char *cmd, char **env, int input_fd, int output_fd)
{
	if (!cmd || !env)
		return (1);
	return (forking(cmd, env, input_fd, output_fd));
}

int	executesingleexternalcommand(char *cmd, t_env *shell_env,
		int input_fd, int output_fd)
{
	char	**env_array;
	int		exit_code;

	if (!cmd || !shell_env)
		return (1);
	env_array = stringenv(shell_env);
	if (!env_array)
	{
		perror("stringenv");
		return (1);
	}
	exit_code = checkandexecute(cmd, env_array, input_fd, output_fd);
	free_array(env_array);
	return (exit_code);
}
