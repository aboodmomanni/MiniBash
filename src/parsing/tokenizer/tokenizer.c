/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 21:07:13 by kadas             #+#    #+#             */
/*   Updated: 2026/02/21 23:40:11 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

static void	eof_check(t_token *eof, t_token **list)
{
	if (eof)
	{
		eof->val = NULL;
		eof->type = T_EOF;
		eof->quote_val = 0;
		eof->next = NULL;
		ft_listadd_back(list, eof);
	}
}

t_token	*tokenize(char *input)
{
	int		i;
	t_token	*list;
	t_token	*eof;

	list = NULL;
	i = 0;
	while (input[i])
	{
		while (input[i] == ' ' || (input[i] >= 9 && input[i] <= 13))
			i++;
		if (!input[i])
			break ;
		if (isoperator(input, i))
			operator(input, &i, &list);
		else
			word(input, &i, &list, '\0');
		if (list && ft_listlast(list)->type == T_ERROR)
			return (list);
	}
	eof = malloc(sizeof(t_token));
	eof_check(eof, &list);
	return (list);
}
