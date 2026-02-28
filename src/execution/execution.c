/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 22:00:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:12:03 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../parsing/main/mini_shell.h"
#include "main.h"

int	intialize_info(t_pipeline *pipes, t_env **listedenv, t_pipe_context *info)
{
	info->env = stringenv(*listedenv);
	if (!info->env)
	{
		perror("stringenv");
		return (1);
	}
	info->cmd_count = pipes->num_commands;
	info->pipes = pipesmaker(pipes->num_commands - 1);
	if (!info->pipes)
	{
		free_array(info->env);
		return (1);
	}
	return (0);
}

int	singlecmd(t_command *commands, t_env **listedenv)
{
	int		code;
	int		out;
	char	*tempcmd;

	code = 0;
	if (is_builtin(commands->args[0]))
	{
		if (commands->output_fd > STDOUT_FILENO)
			out = commands->output_fd;
		else
			out = STDOUT_FILENO;
		return (execute_builtin(listedenv, out, commands->args, &code));
	}
	else
	{
		tempcmd = make_to_oneline_string(commands->args);
		if (!tempcmd)
			return (1);
		code = executesingleexternalcommand(tempcmd, *listedenv,
				commands->input_fd, commands->output_fd);
		free(tempcmd);
		return (code);
	}
}

int	execution_main(char **env, t_pipeline *pipes, t_command *cmds, t_env **list)
{
	t_pipe_context	info;

	(void)env;
	if (!cmds->args[0])
		return (1);
	if (pipes->num_commands == 1)
	{
		return (singlecmd(cmds, list));
	}
	else if (pipes->num_commands > 1)
	{
		if (intialize_info(pipes, list, &info) != 0)
			return (1);
		pipeiteration(cmds, info);
		free_array(info.env);
		return (0);
	}
	return (1);
}
