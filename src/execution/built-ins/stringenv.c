/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stringenv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 18:53:26 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:24:22 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"
#include "../includes/pipex.h"

char	**freetilli(char **ready, int here)
{
	int	i;

	i = 0;
	while (i < here)
	{
		free(ready[i]);
		i++;
	}
	free(ready);
	return (NULL);
}

int	envline(t_env *env)
{
	int	len;

	len = 0;
	while (env)
	{
		len++;
		env = env->next;
	}
	return (len);
}

char	**stringenv(t_env *env)
{
	char	**ready;
	int		i;
	char	*tmp;

	i = 0;
	ready = malloc(sizeof(char *) * (envline(env) + 1));
	if (!ready)
		return (NULL);
	while (env)
	{
		tmp = ft_strjoin(env->key, "=");
		if (!tmp)
			return (freetilli(ready, i));
		if (env->value)
			ready[i] = ft_strjoin(tmp, env->value);
		else
			ready[i] = ft_strdup(env->key);
		free(tmp);
		if (!ready[i])
			return (freetilli(ready, i));
		i++;
		env = env->next;
	}
	ready[i] = NULL;
	return (ready);
}
