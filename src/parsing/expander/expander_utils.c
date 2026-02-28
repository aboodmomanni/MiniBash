/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 18:23:00 by kadas             #+#    #+#             */
/*   Updated: 2026/02/22 19:12:33 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

static int	is_exit_status(int *i, int exit_status, char **res)
{
	char	*exit_str;
	int		j;

	exit_str = ft_itoa(exit_status);
	if (!exit_str)
	{
		free(*res);
		return (-1);
	}
	j = 0;
	while (exit_str[j])
	{
		*res = add_char(*res, exit_str[j]);
		if (!*res)
		{
			free(exit_str);
			return (-1);
		}
		j++;
	}
	free(exit_str);
	(*i) += 2;
	return (1);
}

static int	check_error(char *s, char **res)
{
	if (!s)
	{
		free(*res);
		return (0);
	}
	return (1);
}

static int	is_expand(char **env, t_token *tmp, int *i, char **res)
{
	int		j;
	char	*var_name;
	char	*var_value;

	var_name = extract_var_name(tmp->val, i);
	if (!check_error(var_name, res))
		return (-1);
	var_value = get_env_value(var_name, env);
	free(var_name);
	if (!check_error(var_value, res))
		return (-1);
	j = -1;
	while (var_value[++j])
	{
		*res = add_char(*res, var_value[j]);
		if (!*res)
		{
			free(var_value);
			return (-1);
		}
	}
	free(var_value);
	return (1);
}

static int	work(t_token *tmp, char **res, int exit_status, char **env)
{
	int	i;

	i = 0;
	while (tmp->val[i])
	{
		if (tmp->val[i] == '$' && tmp->val[(i) + 1] == '?')
		{
			if (is_exit_status(&i, exit_status, res) == -1)
				return (-1);
		}
		else if ((tmp->val[i] == '$') && ((ft_isalnum(tmp->val[(i) + 1])
					|| tmp->val[(i) + 1] == '_')))
		{
			if (is_expand(env, tmp, &i, res) == -1)
				return (-1);
		}
		else
		{
			*res = add_char(*res, tmp->val[(i)]);
			if (!*res)
				return (-1);
			i++;
		}
	}
	return (1);
}

int	changevalue(t_token *tmp, char **env, int exit_status)
{
	char	*res;

	res = ft_strdup("");
	if (!res)
		return (-1);
	if (work(tmp, &res, exit_status, env) == -1)
		return (-1);
	free(tmp->val);
	tmp->val = res;
	return (1);
}
