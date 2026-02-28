/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commandsexecution.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 19:26:58 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/23 03:02:29 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	messagedisplay(char	*argument)
{
	if (ft_strchr(argument, '/'))
	{
		ft_putstr_fd(argument, 2);
		ft_putstr_fd(": ", 2);
		ft_putstr_fd("No such file or directory\n", 2);
		exit(127);
	}
	else
	{
		ft_putstr_fd(argument, 2);
		ft_putstr_fd(": ", 2);
		ft_putstr_fd("command not found\n", 2);
		exit(127);
	}
}

void	first_cmd(t_command *cmd, t_pipe_context commandconetent)
{
	char	*stringargs;

	stringargs = make_to_oneline_string(cmd->args);
	if (!stringargs)
		exit(1);
	if (cmd->input_fd > STDIN_FILENO)
	{
		if (dup2(cmd->input_fd, STDIN_FILENO) < 0)
			error();
		close(cmd->input_fd);
	}
	if (dup2(commandconetent.pipes[0][1], STDOUT_FILENO) < 0)
		error();
	closd_write_read_end(commandconetent.pipes, commandconetent.cmd_count - 1);
	execute_command(stringargs, commandconetent.env);
	free(stringargs);
}

void	mid_cmd(t_command *cmd, t_pipe_context commandconetent, int cmd_index)
{
	char	*stringargs;

	stringargs = make_to_oneline_string(cmd->args);
	if (!stringargs)
		exit(1);
	if (dup2(commandconetent.pipes[cmd_index - 1][0], STDIN_FILENO) < 0)
		error();
	if (dup2(commandconetent.pipes[cmd_index][1], STDOUT_FILENO) < 0)
		error();
	closd_write_read_end(commandconetent.pipes, commandconetent.cmd_count - 1);
	execute_command(stringargs, commandconetent.env);
	free(stringargs);
}

void	last_cmd(t_command *cmd, t_pipe_context commandconetent, int cmd_index)
{
	char	*stringargs;

	if (dup2(commandconetent.pipes[cmd_index - 1][0], STDIN_FILENO) < 0)
		error();
	if (cmd->output_fd > STDOUT_FILENO)
	{
		if (dup2(cmd->output_fd, STDOUT_FILENO) < 0)
			error();
		close(cmd->output_fd);
	}
	closd_write_read_end(commandconetent.pipes, commandconetent.cmd_count - 1);
	stringargs = make_to_oneline_string(cmd->args);
	if (!stringargs)
		exit(1);
	execute_command(stringargs, commandconetent.env);
	free(stringargs);
}

char	*make_to_oneline_string(char **args)
{
	char	*result;
	char	*tmp;
	int		i;

	if (!args || !args[0])
		return (NULL);
	result = ft_strdup(args[0]);
	if (!result)
		return (NULL);
	i = 1;
	while (args[i])
	{
		tmp = ft_strjoin(result, " ");
		free(result);
		if (!tmp)
		{
			return (NULL);
		}
		result = ft_strjoin(tmp, args[i]);
		free(tmp);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}
