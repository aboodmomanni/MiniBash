/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 04:07:49 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:03:20 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

void	update_env_var(t_env **env, char *key, char *value)
{
	t_env	*cur;
	t_env	*new;

	if (!env || !key || !value)
		return ;
	cur = *env;
	while (cur)
	{
		if (ft_strcmp(cur->key, key))
		{
			free(cur->value);
			cur->value = ft_strdup(value);
			return ;
		}
		cur = cur->next;
	}
	new = malloc(sizeof(t_env));
	if (!new)
		return ;
	new->key = ft_strdup(key);
	new->value = ft_strdup(value);
	new->next = *env;
	*env = new;
}

static char	*getpath(char *arg, t_env *env)
{
	t_env	*node;

	if (!arg)
	{
		node = findnode("HOME", env);
		if (!node || !node->value)
			return (NULL);
		return (node->value);
	}
	return (arg);
}

static int	cd_check_args(char **args)
{
	if (args[1] && args[2])
		return (errorm("cd: too many arguments", 1));
	return (0);
}

static int	cd_change_dir(char *path, char *prepath)
{
	if (chdir(path) == -1)
	{
		free(prepath);
		if (access(path, F_OK) == -1)
			return (errorm("cd: no such file or directory", 1));
		if (access(path, X_OK) == -1)
			return (errorm("cd: permission denied", 1));
		return (errorm("cd: not a directory", 1));
	}
	return (0);
}

int	changedirictory(char **args, t_env **env)
{
	char	*prepath;
	char	*path;
	char	cur[MAXPATH];

	if (cd_check_args(args))
		return (1);
	path = getpath(args[1], *env);
	if (!path)
		return (errorm("cd: HOME not set", 1));
	if (!getcwd(cur, MAXPATH))
		return (errorm("cd: getcwd failed", 1));
	prepath = ft_strdup(cur);
	if (!prepath)
		return (errorm("malloc failed", 1));
	if (cd_change_dir(path, prepath))
		return (1);
	update_env_var(env, "OLDPWD", prepath);
	if (getcwd(cur, MAXPATH))
		update_env_var(env, "PWD", cur);
	free(prepath);
	return (0);
}
