/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 02:56:01 by kadas             #+#    #+#             */
/*   Updated: 2026/02/15 02:56:01 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

char	*add_char(char *s, char c)
{
	char	*s1;
	char	*returned;

	s1 = malloc(2);
	if (!s1)
		return (NULL);
	s1[0] = c;
	s1[1] = '\0';
	returned = f_join(s, s1);
	free(s1);
	if (!returned)
		return (NULL);
	return (returned);
}

char	*extract_var_name(char *str, int *i)
{
	char	*name;
	int		start;
	int		len;

	(*i)++;
	start = *i;
	len = 0;
	while (str[start + len] && (isalnum(str[start + len])
			|| str[start + len] == '_'))
		len++;
	name = ft_substr(str, start, len);
	*i = start + len;
	return (name);
}

char	*get_env_value(char *var_name, char **env)
{
	int	i;
	int	len;
	int	j;

	if (!var_name || !env)
		return (ft_strdup(""));
	len = ft_strlen(var_name);
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], var_name, len) == 0 && env[i][len] == '=')
		{
			j = len + 1;
			return (ft_strdup(env[i] + j));
		}
		i++;
	}
	return (ft_strdup(""));
}

t_token	*expander(t_token *token, char **env, int exit_status)
{
	t_token	*tmp;

	tmp = token;
	while (tmp && tmp->type != T_EOF)
	{
		if (tmp->type == T_WORD && tmp->quote_val != 1)
		{
			if (changevalue(tmp, env, exit_status) == -1)
				return (NULL);
		}
		tmp = tmp->next;
	}
	return (token);
}
