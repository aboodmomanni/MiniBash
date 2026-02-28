/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fromfiletoargs.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 02:29:02 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/22 17:23:51 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/builtins.h"

static int	argsnum(int fd)
{
	int		i;
	char	*line;

	line = NULL;
	i = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		i++;
	}
	return (i);
}

char	**filetoargs(int fd)
{
	int		i;
	char	**args;

	args = malloc(sizeof(char *) * argsnum(fd));
	if (!args)
		return (NULL);
	i = 0;
	while (i < argsnum(fd))
	{
		args[i] = get_next_line(fd);
		i++;
	}
	args[i] = NULL;
	return (args);
}
