/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirections.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 02:17:48 by kadas             #+#    #+#             */
/*   Updated: 2026/02/21 23:39:48 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

int	handle_redirection_in(t_token **tmp, t_pipeline *line, int cmd_num)
{
	if ((*tmp)->type == T_REDIR_IN)
	{
		(*tmp) = (*tmp)->next;
		if (!(*tmp) || (*tmp)->type != T_WORD)
			return (-1);
		if (line->commands[cmd_num].input_fd != STDIN_FILENO)
			close(line->commands[cmd_num].input_fd);
		line->commands[cmd_num].input_fd = open((*tmp)->val, O_RDONLY);
		if (line->commands[cmd_num].input_fd == -1)
			return (-1);
	}
	return (0);
}

int	handle_redirection_out(t_token **tmp, t_pipeline *line, int cmd_num)
{
	if ((*tmp)->type == T_REDIR_OUT)
	{
		(*tmp) = (*tmp)->next;
		if (!(*tmp) || (*tmp)->type != T_WORD)
			return (-1);
		if (line->commands[cmd_num].output_fd != STDOUT_FILENO)
			close(line->commands[cmd_num].output_fd);
		line->commands[cmd_num].output_fd = open((*tmp)->val,
				O_WRONLY | O_CREAT | O_TRUNC,
				0644);
		if (line->commands[cmd_num].output_fd == -1)
			return (-1);
	}
	return (0);
}

int	handle_redirection_app(t_token **tmp, t_pipeline *line, int cmd_num)
{
	if ((*tmp)->type == T_REDIR_APP)
	{
		(*tmp) = (*tmp)->next;
		if (!(*tmp) || (*tmp)->type != T_WORD)
			return (-1);
		if (line->commands[cmd_num].output_fd != STDOUT_FILENO)
			close(line->commands[cmd_num].output_fd);
		line->commands[cmd_num].output_fd = open((*tmp)->val,
				O_WRONLY | O_CREAT | O_APPEND,
				0644);
		if (line->commands[cmd_num].output_fd == -1)
			return (-1);
	}
	return (0);
}
