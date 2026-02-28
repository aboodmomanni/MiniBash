/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenlist.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 21:07:13 by kadas             #+#    #+#             */
/*   Updated: 2026/02/21 23:40:15 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

void	ft_listadd_back(t_token **list, t_token *new)
{
	t_token	*temp;

	if (!list || !new)
		return ;
	if (*list == NULL)
	{
		*list = new;
		return ;
	}
	temp = *list;
	while (temp->next)
		temp = temp->next;
	temp->next = new;
}

int	ft_listsize(t_token *list)
{
	int	i;

	i = 0;
	if (!list)
		return (0);
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

t_token	*ft_listnew(char *content)
{
	t_token	*t;

	t = malloc(sizeof(t_token));
	if (!t)
		return (NULL);
	t->val = content;
	t->next = NULL;
	return (t);
}

void	ft_listclear(t_token **list)
{
	t_token	*current;
	t_token	*next;

	if (!list)
		return ;
	current = *list;
	while (current)
	{
		next = current->next;
		if (current->val)
			free(current->val);
		free(current);
		current = next;
	}
	*list = NULL;
}

t_token	*ft_listlast(t_token *list)
{
	if (!list)
		return (NULL);
	while (list->next)
	{
		list = list->next;
	}
	return (list);
}
