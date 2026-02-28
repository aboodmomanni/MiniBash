/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 16:56:25 by kadas             #+#    #+#             */
/*   Updated: 2026/02/22 19:19:31 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

int	number_of_commands(t_token *t)
{
	int	counter;

	counter = 1;
	while (t)
	{
		if (t->type == T_PIPE)
			counter++;
		t = t->next;
	}
	return (counter);
}

void	initial_commands(t_pipeline *line)
{
	int	i;

	i = 0;
	while (i < line->num_commands)
	{
		line->commands[i].args = NULL;
		line->commands[i].input_fd = STDIN_FILENO;
		line->commands[i].output_fd = STDOUT_FILENO;
		i++;
	}
}

int	args_malloc(t_token *tmp)
{
	t_token	*i;
	int		counter;

	i = tmp;
	counter = 0;
	while (i && i->type != T_EOF && i->type != T_PIPE)
	{
		if (i->type == T_WORD)
			counter++;
		else if (i->type == T_REDIR_IN || i->type == T_REDIR_OUT
			|| i->type == T_REDIR_APP || i->type == T_HEREDOC)
			i = i->next;
		i = i->next;
		if (!i)
			break ;
	}
	return (counter);
}

void	free_cmd_args(t_pipeline *line)
{
	int		i;
	int		j;
	char	*s;

	i = -1;
	if (!line)
		return ;
	while (++i < line->num_commands)
	{
		j = 0;
		if (line->commands[i].args)
		{
			s = line->commands[i].args[j];
			while (s)
			{
				free(line->commands[i].args[j]);
				j++;
				s = line->commands[i].args[j];
			}
		}
		if (line->commands[i].args)
			free(line->commands[i].args);
	}
	if (line->commands)
		free(line->commands);
}

int	handle_redirections(t_token **tmp, t_pipeline *line, int cmd_num)
{
	int	heredoc_fd;

	if ((*tmp)->type == T_REDIR_IN)
		return (handle_redirection_in(tmp, line, cmd_num));
	else if ((*tmp)->type == T_REDIR_OUT)
		return (handle_redirection_out(tmp, line, cmd_num));
	else if ((*tmp)->type == T_REDIR_APP)
		return (handle_redirection_app(tmp, line, cmd_num));
	else if ((*tmp)->type == T_HEREDOC)
	{
		heredoc_fd = handle_heredoc(tmp);
		if (heredoc_fd == -1)
			return (-1);
		else
		{
			if (line->commands[cmd_num].input_fd != STDIN_FILENO)
				close(line->commands[cmd_num].input_fd);
			line->commands[cmd_num].input_fd = heredoc_fd;
		}
	}
	return (0);
}
