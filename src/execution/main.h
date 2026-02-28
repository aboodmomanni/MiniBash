/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 17:33:07 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 18:06:07 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include "includes/pipex.h"
# include "includes/builtins.h"

int	is_builtin(char *cmd);
int	execute_builtin(t_env **env, int fd, char **args, int *code);
int	execution_main(char **env, t_pipeline *pipes, t_command *commands,
		t_env **listedenv);
int	singlecmd(t_command *commands, t_env **listedenv);
int	intialize_info(t_pipeline *pipes, t_env **listedenv,
		t_pipe_context *info);

#endif