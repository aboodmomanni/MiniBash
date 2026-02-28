/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operator.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 21:07:13 by kadas             #+#    #+#             */
/*   Updated: 2026/02/21 23:40:08 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

t_type	token_type(char *input, int i)
{
	if ((input[i] == '>' && input[(i + 1)] == '>'))
		return (T_REDIR_APP);
	else if (input[i] == '<' && input[(i + 1)] == '<')
		return (T_HEREDOC);
	else if (input[i] == '|')
		return (T_PIPE);
	else if (input[i] == '>')
		return (T_REDIR_OUT);
	else if (input[i] == '<')
		return (T_REDIR_IN);
	return (T_ERROR);
}

int	isoperator(char *input, int i)
{
	if ((input[i] == '>' && input[(i + 1)] == '>'))
		return (1);
	if (((input[i] == '<' && input[(i + 1)] == '<')))
		return (1);
	if (input[i] == '|' || input[i] == '>' || input[i] == '<')
		return (1);
	return (0);
}

static void	handle_two_operators(t_token *token, char *input, int *i,
		t_token **list)
{
	char	*s;

	s = malloc(sizeof(char) * 3);
	if (!s)
	{
		free(token);
		return ;
	}
	s[0] = input[*i];
	s[1] = input[*i + 1];
	s[2] = '\0';
	token->val = s;
	token->type = token_type(input, *i);
	token->quote_val = 0;
	token->next = NULL;
	*i += 2;
	ft_listadd_back(list, token);
}

static void	handle_one_operators(t_token *token, char *input, int *i,
		t_token **list)
{
	char	*s;

	s = malloc(sizeof(char) * 2);
	if (!s)
	{
		free(token);
		return ;
	}
	s[0] = input[*i];
	s[1] = '\0';
	token->val = s;
	token->type = token_type(input, *i);
	token->next = NULL;
	token->quote_val = 0;
	*i += 1;
	ft_listadd_back(list, token);
}

void	operator(char *input, int *i, t_token **list)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return ;
	if ((input[*i] == '>' && input[(*i + 1)] == '>') || (input[*i] == '<'
			&& input[(*i + 1)] == '<'))
	{
		handle_two_operators(token, input, i, list);
		return ;
	}
	handle_one_operators(token, input, i, list);
}
