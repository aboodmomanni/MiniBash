/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 18:49:37 by aalmoman          #+#    #+#             */
/*   Updated: 2026/02/23 03:02:38 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <sys/wait.h>
# include <fcntl.h>
# include "../libft/libft.h"
# include "../includes/builtins.h"

typedef struct s_pipe_context
{
	int		**pipes;
	char	**env;
	int		cmd_count;
}	t_pipe_context;

void	error(void);
void	free_array(char **array);
void	close_fds(int fd1, int fd2);
void	close_fds_error(int fd1, int fd2);
char	*check_path(char **env);
char	*join_path(char *dir, char *cmd);
char	*find_path(char *cmd, char **env);
char	*absolute_path_checker(char *cmd, char **env);
void	execute_command(char *cmd_str, char **env);
int		validate_command(char *cmd, char **env);
void	first_cmd(t_command *cmd, t_pipe_context commandconetent);
void	mid_cmd(t_command *cmd, t_pipe_context commandconetent,
			int cmd_index);
void	last_cmd(t_command *cmd, t_pipe_context commandconetent,
			int cmd_index);
void	messagedisplay(char	*argument);
int		avlength(char **av);
int		freepipes(int **pipes, int pos);
void	close_all_fds(int **pipes, int pipesnum);
void	pipeiteration(t_command *cmd_list, t_pipe_context commandconetent);
int		**pipesmaker(int cmdnum);
void	closd_write_read_end(int **pipes, int pipesnum);
void	heredoc(char *del, char **argv, int *ac);
void	modifyargs(char **argv, int *ac);
void	read_heredoc(int tempfd, char *del);
int		checkandexecute(char *cmd, char **env, int input_fd, int output_fd);
int		executesingleexternalcommand(char *cmd, t_env *shell_env,
			int input_fd, int output_fd);
char	*make_to_oneline_string(char **args);

#endif