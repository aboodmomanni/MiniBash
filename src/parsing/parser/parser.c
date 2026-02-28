/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 02:33:36 by kadas             #+#    #+#             */
/*   Updated: 2026/02/22 19:24:37 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main/mini_shell.h"

void	initialize_line(t_pipeline *line)
{
	line->num_commands = 0;
	line->exit_status = 0;
	line->commands = NULL;
}

static int	handler(t_token **tmp, t_pipeline *line, int cmd_num,
		int *cmd_words)
{
	while ((*tmp) && (*tmp)->type != T_EOF && (*tmp)->type != T_PIPE)
	{
		if ((*tmp)->type == T_WORD)
		{
			line->commands[cmd_num].args[*cmd_words] = ft_strdup((*tmp)->val);
			if (!line->commands[cmd_num].args[*cmd_words])
			{
				free_cmd_args(line);
				return (-1);
			}
			(*cmd_words)++;
		}
		else
		{
			if (handle_redirections(tmp, line, cmd_num) == -1)
				return (-1);
		}
		(*tmp) = (*tmp)->next;
	}
	return (0);
}

static int	fill_commands(t_pipeline *line, t_token *tokens)
{
	t_token	*tmp;
	int		cmd_num;
	int		args_size;
	int		cmd_words;

	cmd_num = -1;
	tmp = tokens;
	while (tmp && tmp->type != T_EOF && ++cmd_num < line->num_commands)
	{
		args_size = args_malloc(tmp);
		line->commands[cmd_num].args = malloc(sizeof(char *) * (args_size + 1));
		if (!line->commands[cmd_num].args)
		{
			free_cmd_args(line);
			return (-1);
		}
		cmd_words = 0;
		line->commands[cmd_num].args[args_size] = NULL;
		if (handler(&tmp, line, cmd_num, &cmd_words) == -1)
			return (-1);
		line->commands[cmd_num].args[cmd_words] = NULL;
		if (tmp && tmp->type == T_PIPE)
			tmp = tmp->next;
	}
	return (0);
}

t_pipeline	*parse(t_token *tokens)
{
	t_pipeline	*line;

	line = malloc(sizeof(t_pipeline));
	if (!line)
		return (NULL);
	initialize_line(line);
	if (!validate_syntax(tokens))
	{
		line->exit_status = 2;
		return (line);
	}
	line->num_commands = number_of_commands(tokens);
	line->commands = malloc(sizeof(t_command) * line->num_commands);
	if (!line->commands)
	{
		line->exit_status = 1;
		return (line);
	}
	initial_commands(line);
	if (fill_commands(line, tokens) == -1)
	{
		line->exit_status = 1;
		return (line);
	}
	return (line);
}
