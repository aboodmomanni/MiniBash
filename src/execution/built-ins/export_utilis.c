/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utilis.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 03:40:54 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/11 18:26:02 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

void	updatevalue(t_env *env, char *value)
{
	if (!env)
		return ;
	if (env->value)
		free(env->value);
	if (value)
		env->value = ft_strdup(value);
	else
		env->value = NULL;
}

void	addvariable(char *key, char *value, t_env **env)
{
	t_env	*temp;

	if (!key || !env)
		return ;
	temp = malloc(sizeof(t_env));
	if (!temp)
		return ;
	temp->key = ft_strdup(key);
	if (!temp->key)
	{
		free(temp);
		return ;
	}
	if (value)
		temp->value = ft_strdup(value);
	else
		temp->value = NULL;
	temp->next = *env;
	*env = temp;
}

int	validate(char *key)
{
	int	i;

	if (!key || !key[0])
		return (0);
	if (!ft_isalpha(key[0]) && key[0] != '_')
		return (0);
	i = 1;
	while (key[i])
	{
		if (!ft_isalnum(key[i]) && key[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	printenv(t_env *env, int fd)
{
	while (env)
	{
		ft_putstr_fd("declare -x ", fd);
		ft_putstr_fd(env->key, fd);
		if (env->value)
		{
			ft_putstr_fd("=\"", fd);
			ft_putstr_fd(env->value, fd);
			ft_putstr_fd("\"", fd);
		}
		ft_putstr_fd("\n", fd);
		env = env->next;
	}
}

int	errorm(char *message, int errorcode)
{
	ft_putstr_fd(message, 2);
	ft_putchar_fd('\n', 2);
	return (errorcode);
}
