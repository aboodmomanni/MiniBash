/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_shell.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 20:23:57 by kadas             #+#    #+#             */
/*   Updated: 2026/02/23 02:22:46 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINI_SHELL_H
# define MINI_SHELL_H

# include <fcntl.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdlib.h>
# include <unistd.h>
# include "../../execution/libft/libft.h"
# include "../../execution/includes/builtins.h"
# include "../../execution/includes/pipex.h"
# include "../../execution/main.h"
# include <readline/history.h>

typedef enum e_type
{
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_REDIR_APP,
	T_HEREDOC,
	T_WORD,
	T_EOF,
	T_ERROR
}					t_type;

typedef struct s_token
{
	char			*val;
	t_type			type;
	struct s_token	*next;
	int				quote_val;
}					t_token;

void				ft_listclear(t_token **list);
t_token				*ft_listnew(char *content);
int					ft_listsize(t_token *list);
void				ft_listadd_back(t_token **list, t_token *new);
t_token				*ft_listlast(t_token *list);
void				word(char *input, int *i, t_token **list, char q);
t_type				token_type(char *input, int i);
int					isoperator(char *input, int i);
void				operator(char *input, int *i, t_token **list);
t_token				*tokenize(char *input);
extern int			g_signals;

int					argc_argv_check(int argc, char **argv);
void				initialize_line(t_pipeline *line);
t_pipeline			*parse(t_token *tokens);
int					handle_redirection_in(t_token **tmp, t_pipeline *line,
						int cmd_num);
int					handle_redirection_out(t_token **tmp, t_pipeline *line,
						int cmd_num);
int					handle_redirection_app(t_token **tmp, t_pipeline *line,
						int cmd_num);
void				exec_signals(void);
int					handle_heredoc(t_token **tmp);
int					number_of_commands(t_token *t);
void				initial_commands(t_pipeline *line);
int					args_malloc(t_token *tmp);
void				free_cmd_args(t_pipeline *line);
int					handle_redirections(t_token **tmp, t_pipeline *line,
						int cmd_num);
int					validate_syntax(t_token *token);
int					validate_redirections(t_token *token);
void				free_pipeline(t_pipeline *line);
int					is_redirection(t_token *token);
int					signal_handler(char **line);
int					heredoc_helper(int fd[2], int result);

void				main_signals(void);
int					changevalue(t_token *tmp, char **env, int exit_status);
char				*get_env_value(char *var_name, char **env);
char				*extract_var_name(char *str, int *i);
char				*add_char(char *s, char c);
t_token				*expander(t_token *token, char **env, int exit_status);

#endif