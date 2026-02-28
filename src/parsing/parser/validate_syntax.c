/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_syntax.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 02:07:48 by kadas             #+#    #+#             */
/*   Updated: 2026/02/07 02:07:48 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

int	is_redirection(t_token *token)
{
	if (token->type == T_REDIR_IN || token->type == T_REDIR_OUT
		|| token->type == T_REDIR_APP || token->type == T_HEREDOC)
		return (1);
	return (0);
}

static int	validate_start_end_pipe(t_token *token)
{
	if (token->type == T_PIPE)
		return (0);
	while (token && token->next && token->next->type != T_EOF)
		token = token->next;
	if (token->type == T_PIPE || is_redirection(token))
		return (0);
	return (1);
}

static int	has_word_both_sides(t_token *token)
{
	int	counter;
	int	pipes;

	counter = 0;
	pipes = 0;
	while (token && token->type != T_EOF)
	{
		if (token->type == T_WORD)
			counter = 1;
		if (token->type == T_PIPE)
		{
			if (counter == 0)
				return (0);
			counter = 0;
			pipes = 1;
		}
		token = token->next;
	}
	if (pipes && counter == 0)
		return (0);
	return (1);
}

static int	double_pipes(t_token *token)
{
	while (token && token->type != T_EOF)
	{
		if (token->type == T_PIPE && token->next
			&& token->next->type == T_PIPE)
			return (0);
		token = token->next;
	}
	return (1);
}

int	validate_syntax(t_token *token)
{
	if (!token)
		return (0);
	if (!validate_redirections(token))
	{
		write(2,
			"minishell: syntax error near unexpected token `newline'\n", 57);
		return (0);
	}
	if (token->type == T_EOF)
		return (1);
	if (!validate_start_end_pipe(token) || !double_pipes(token))
	{
		write(2, "syntax error near unexpected token `|'\n", 40);
		return (0);
	}
	if (!has_word_both_sides(token))
	{
		write(2, "syntax error near unexpected token `newline'\n", 46);
		return (0);
	}
	return (1);
}
