/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envtolist.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 03:24:39 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:23:31 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"
#include "../includes/pipex.h"

static void	setkeynvalue(char *env, char **key, char **value)
{
	char	*equalpos;

	equalpos = ft_strchr(env, '=');
	if (equalpos)
	{
		*key = ft_substr(env, 0, equalpos - env);
		*value = ft_strdup(equalpos + 1);
	}
	else
	{
		*key = ft_strdup(env);
		*value = NULL;
	}
}

static void	newnode(char *env, t_env **listedenv)
{
	t_env	*node;
	char	*key;
	char	*value;

	key = NULL;
	value = NULL;
	setkeynvalue(env, &key, &value);
	if (key)
	{
		node = malloc(sizeof(t_env));
		if (!node)
		{
			free(key);
			if (value)
				free(value);
			return ;
		}
		node->key = key;
		node->value = value;
		node->next = *listedenv;
		*listedenv = node;
	}
}

t_env	*setup_environment(char **env)
{
	t_env	*listedenv;
	int		i;

	listedenv = NULL;
	i = 0;
	if (!env)
		return (NULL);
	while (env[i])
		newnode(env[i++], &listedenv);
	return (listedenv);
}

void	freeenv(t_env *env)
{
	t_env	*temp;

	while (env)
	{
		temp = env;
		env = env->next;
		free(temp->key);
		if (temp->value)
			free(temp->value);
		free(temp);
	}
}
