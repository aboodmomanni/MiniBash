/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:22:14 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 01:19:32 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include <limits.h>
# include <stdlib.h>
# include "../libft/libft.h"
# define MAXPATH 4096

typedef struct s_command
{
	char		**args;
	int			input_fd;
	int			output_fd;
}				t_command;

typedef struct s_pipeline
{
	t_command	*commands;
	int			num_commands;
	int			exit_status;
}				t_pipeline;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

char	**filetoargs(int fd);
int		errorm(char *message, int errorcode);
int		isnum(char *string);
int		env(t_env *env, int fd);
void	update_env_var(t_env **env, char *key, char *value);
int		export(char **args, t_env **env, int fd);
void	printenv(t_env *env, int fd);
void	updatevalue(t_env *env, char *value);
void	addvariable(char *key, char *value, t_env **env);
int		validate(char *key);
t_env	*findnode(char *key, t_env *env);
t_env	*setup_environment(char **env);
void	freeenv(t_env *env);
int		parse_arg(char *arg, char **key, char **value);
int		changedirictory(char **args, t_env **env);
int		pwd(int fd);
int		echo(char **args, int fd);
int		builtin_exit(char **args, int exitcode);
int		unset(char **args, t_env **env);
char	**freetilli(char **ready, int here);
int		envline(t_env *env);
char	**stringenv(t_env *env);

#endif