/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 02:29:56 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/11 18:26:02 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

t_env	*findnode(char *key, t_env *env)
{
	while (env)
	{
		if (ft_strcmp(env->key, key))
			return (env);
		env = env->next;
	}
	return (NULL);
}

static void	print_error(char *arg)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
}

int	parse_arg(char *arg, char **key, char **value)
{
	char	*equal;
	int		len;

	equal = ft_strchr(arg, '=');
	if (!equal)
	{
		*key = ft_strdup(arg);
		*value = NULL;
	}
	else
	{
		len = equal - arg;
		*key = ft_substr(arg, 0, len);
		*value = ft_strdup(equal + 1);
	}
	if (!*key)
		return (0);
	return (1);
}

static int	handle_arg(char *arg, t_env **env)
{
	char	*key;
	char	*value;
	t_env	*node;

	if (!parse_arg(arg, &key, &value))
		return (1);
	if (!validate(key))
	{
		print_error(arg);
		free(key);
		if (value)
			free(value);
		return (1);
	}
	node = findnode(key, *env);
	if (node && (value || ft_strchr(arg, '=')))
		updatevalue(node, value);
	else if (!node)
		addvariable(key, value, env);
	free(key);
	if (value)
		free(value);
	return (0);
}

int	export(char **args, t_env **env, int fd)
{
	int	i;
	int	ret;

	if (!args[1])
	{
		printenv(*env, fd);
		return (0);
	}
	ret = 0;
	i = 1;
	while (args[i])
	{
		if (handle_arg(args[i], env))
			ret = 1;
		i++;
	}
	return (ret);
}
