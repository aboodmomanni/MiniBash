NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror

INCLUDES = -I parsing/main \
           -I parsing/tokenizer \
           -I parsing/parser \
           -I parsing/expander \
           -I execution/includes \
           -I execution/libft

SRCS = parsing/main/main.c \
       parsing/main/signals.c \
       parsing/tokenizer/tokenizer.c \
       parsing/tokenizer/tokenlist.c \
       parsing/tokenizer/operator.c \
       parsing/tokenizer/word.c \
       parsing/parser/parser.c \
       parsing/parser/parser_helper.c \
       parsing/parser/handle_heredoc.c \
       parsing/parser/handle_heredoc_helper.c \
       parsing/parser/handle_redirections.c \
       parsing/parser/validate_syntax.c \
       parsing/parser/validate_redirection_and_free.c \
       parsing/expander/expander.c \
       parsing/expander/expander_utils.c \

SRCS += execution/execution.c \
        execution/mainutilis.c \
        execution/built-ins/cd.c \
        execution/built-ins/echo.c \
        execution/built-ins/env.c \
        execution/built-ins/envtolist.c \
        execution/built-ins/exit.c \
        execution/built-ins/export.c \
        execution/built-ins/export_utilis.c \
        execution/built-ins/fromfiletoargs.c \
        execution/built-ins/pwd.c \
        execution/built-ins/stringenv.c \
        execution/built-ins/unset.c \
        execution/pipeline/commandsexecution.c \
        execution/pipeline/her_doc.c \
        execution/pipeline/pipelineutils.c \
        execution/pipeline/pipex.c \
        execution/pipeline/singliecommand.c \
        execution/pipeline/utils.c \
        execution/pipeline/utils2.c \

SRCS += execution/libft/ft_atoi.c \
        execution/libft/ft_bzero.c \
        execution/libft/ft_calloc.c \
        execution/libft/ft_isalnum.c \
        execution/libft/ft_isalpha.c \
        execution/libft/ft_isascii.c \
        execution/libft/ft_isdigit.c \
        execution/libft/ft_isprint.c \
        execution/libft/ft_itoa.c \
        execution/libft/ft_lstadd_back_bonus.c \
        execution/libft/ft_lstadd_front_bonus.c \
        execution/libft/ft_lstclear_bonus.c \
        execution/libft/ft_lstdelone_bonus.c \
        execution/libft/ft_lstiter_bonus.c \
        execution/libft/ft_lstlast_bonus.c \
        execution/libft/ft_lstmap_bonus.c \
        execution/libft/ft_lstnew_bonus.c \
        execution/libft/ft_lstsize_bonus.c \
        execution/libft/ft_memchr.c \
        execution/libft/ft_memcmp.c \
        execution/libft/ft_memcpy.c \
        execution/libft/ft_memmove.c \
        execution/libft/ft_memset.c \
        execution/libft/ft_putchar_fd.c \
        execution/libft/ft_putendl_fd.c \
        execution/libft/ft_putnbr_fd.c \
        execution/libft/ft_putstr_fd.c \
        execution/libft/ft_split.c \
        execution/libft/ft_strchr.c \
        execution/libft/ft_strcmp.c \
        execution/libft/ft_strdup.c \
        execution/libft/ft_striteri.c \
        execution/libft/ft_strjoin.c \
        execution/libft/ft_strlcat.c \
        execution/libft/ft_strlcpy.c \
        execution/libft/ft_strlen.c \
        execution/libft/ft_strmapi.c \
        execution/libft/ft_strncmp.c \
        execution/libft/ft_strnstr.c \
        execution/libft/ft_strrchr.c \
        execution/libft/ft_strtrim.c \
        execution/libft/ft_substr.c \
        execution/libft/ft_tolower.c \
        execution/libft/ft_toupper.c \
        execution/libft/get_next_line.c \
        execution/libft/get_next_line_utils.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -lreadline -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re