/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 20:23:17 by kadas             #+#    #+#             */
/*   Updated: 2026/02/23 02:20:48 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

static void	setup_env(t_env **env_in_list, char **envp)
{
	*env_in_list = setup_environment(envp);
	if (!*env_in_list)
		exit(1);
}

static void	main_helper1(t_token **token, int exit_status)
{
	char	*s;

	*token = NULL;
	s = readline("minishell% ");
	if (!s)
	{
		write(STDOUT_FILENO, "exit\n", 5);
		exit(exit_status);
	}
	if (!s[0])
	{
		free(s);
		return ;
	}
	add_history(s);
	*token = tokenize(s);
	free(s);
}

static int	parse_and_check(t_pipeline **p, t_token **t, int *code, char ***env)
{
	*p = parse((*t));
	ft_listclear(t);
	if (!*p)
		exit(1);
	if ((*p)->exit_status != 0)
	{
		*code = (*p)->exit_status;
		free_pipeline(*p);
		free_array(*env);
		return (0);
	}
	return (1);
}

static int	main_helper2(t_token **token, char ***e, int *code, t_pipeline **p)
{
	if (!(*token))
	{
		free_array(*e);
		return (0);
	}
	if (ft_listlast((*token))->type == T_ERROR)
	{
		*code = 2;
		ft_listclear(token);
		free_array(*e);
		return (0);
	}
	(*token) = expander((*token), *e, *code);
	if (!(*token))
		exit(1);
	return (parse_and_check(p, token, code, e));
}

int	main(int argc, char **argv, char **envp)
{
	t_env		*env_in_list;
	char		**new_env;
	int			exit_status;
	t_pipeline	*p;
	t_token		*token;

	argc_argv_check (argc, argv);
	exit_status = 0;
	setup_env(&env_in_list, envp);
	while (1)
	{
		main_signals();
		g_signals = 0;
		new_env = stringenv(env_in_list);
		if (!new_env)
			exit(1);
		main_helper1(&token, exit_status);
		if (!main_helper2(&token, &new_env, &exit_status, &p))
			continue ;
		exec_signals();
		exit_status = execution_main(new_env, p, p->commands, &env_in_list);
		free_array(new_env);
		free_pipeline(p);
	}
	return (0);
}
