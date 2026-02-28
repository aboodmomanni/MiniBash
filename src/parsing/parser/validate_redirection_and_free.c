/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_redirection_and_free.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 03:11:09 by kadas             #+#    #+#             */
/*   Updated: 2026/02/07 03:11:09 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

int	validate_redirections(t_token *token)
{
	while (token && token->type != T_EOF)
	{
		if (is_redirection(token))
		{
			if (!token->next || token->next->type != T_WORD)
			{
				return (0);
			}
		}
		token = token->next;
	}
	return (1);
}

void	free_pipeline(t_pipeline *line)
{
	int	i;

	if (!line)
		return ;
	i = 0;
	while (i < line->num_commands)
	{
		if (line->commands[i].input_fd != STDIN_FILENO)
			close(line->commands[i].input_fd);
		if (line->commands[i].output_fd != STDOUT_FILENO)
			close(line->commands[i].output_fd);
		i++;
	}
	free_cmd_args(line);
	free(line);
}
