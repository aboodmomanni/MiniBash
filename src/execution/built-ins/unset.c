/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 19:02:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:17:35 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

static void	free_node(t_env *node)
{
	free(node->key);
	free(node->value);
	free(node);
}

int	unset(char **args, t_env **env)
{
	t_env	*curr;
	t_env	*prev;
	int		i;

	i = 0;
	while (args[++i])
	{
		prev = NULL;
		curr = *env;
		while (curr)
		{
			if (ft_strcmp(curr->key, args[i]))
			{
				if (prev)
					prev->next = curr->next;
				else
					*env = curr->next;
				free_node(curr);
				break ;
			}
			prev = curr;
			curr = curr->next;
		}
	}
	return (0);
}
