/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 21:07:13 by kadas             #+#    #+#             */
/*   Updated: 2026/02/21 23:40:20 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

static int	word_helper1(char *input, int *i, char *q, int *singleq)
{
	int	doubleq;

	doubleq = 0;
	while (input[*i])
	{
		if (!(*q) && (input[*i] == '\'' || input[*i] == '"'))
		{
			if (input[*i] == '\'')
				*singleq = 1;
			else
				doubleq = 1;
			*q = input[*i];
		}
		else if (*q && input[*i] == *q)
			*q = 0;
		else if (!(*q) && (input[*i] == ' ' || (input[*i] >= 9
					&& input[*i] <= 13) || isoperator(input, *i)))
			break ;
		(*i)++;
	}
	return (doubleq);
}

static char	*word_helper2(int *i, int j, char *input)
{
	char	*s;
	int		k;
	char	q;

	k = 0;
	s = malloc(sizeof(char) * ((*i) - j) + 1);
	if (!s)
		return (NULL);
	q = '\0';
	while (j < *i)
	{
		if (!q && (input[j] == '\'' || input[j] == '"'))
			q = input[j];
		else if (q && (input[j] == q))
			q = '\0';
		else
			s[k++] = input[j];
		j++;
	}
	s[k] = '\0';
	return (s);
}

static int	quote_check(char q, t_token *token, t_token **list)
{
	if (q)
	{
		token->type = T_ERROR;
		token->val = NULL;
		token->quote_val = 0;
		token->next = NULL;
		ft_listadd_back(list, token);
		return (0);
	}
	return (1);
}

static void	token_list(int singleq, int doubleq, t_token *token, t_token **list)
{
	if (singleq && !doubleq)
		token->quote_val = 1;
	else if (!singleq && doubleq)
		token->quote_val = 2;
	else if (singleq && doubleq)
		token->quote_val = 3;
	else
		token->quote_val = 0;
	token->type = T_WORD;
	token->next = NULL;
	ft_listadd_back(list, token);
}

void	word(char *input, int *i, t_token **list, char q)
{
	t_token	*token;
	char	*s;
	int		j;
	int		singleq;
	int		doubleq;

	token = malloc(sizeof(t_token));
	if (!token)
		return ;
	j = *i;
	singleq = 0;
	doubleq = word_helper1(input, i, &q, &singleq);
	if (!quote_check(q, token, list))
		return ;
	s = word_helper2(i, j, input);
	if (!s)
	{
		free(token);
		return ;
	}
	token->val = s;
	token_list(singleq, doubleq, token, list);
}
