/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:26:15 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/28 00:24:02 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "gc.h"
# include "libft.h"
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stddef.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIRECT_IN,
	TOKEN_REDIRECT_OUT,
	TOKEN_REDIRECT_APPEND,
	TOKEN_HERE_DOC,
	TOKEN_ERROR
}					t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	int				position;
}					t_token;

typedef enum e_redir_type
{
	REDIR_INPUT,
	REDIR_OUTPUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}					t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*filename;
	int				heredoc_fd;
	struct s_redir	*next;
}					t_redir;

typedef struct s_command
{
	char			**args;
	t_redir			*redirections;
}					t_command;

typedef struct s_pipeline
{
	t_command		*commands;
	int				cmd_count;
	int				has_pipe;
}					t_pipeline;

/*====================== parsing =====================*/

typedef struct s_tstate
{
	t_token			*tokens;
	int				cap;
	int				count;
	int				i;
}					t_tstate;

typedef struct s_ps
{
	t_command		*cmd;
	t_token			*tokens;
	int				start;
	int				end;
	int				arg_index;
}					t_ps;

typedef struct s_pv
{
	char			*res;
	int				cap;
	int				len;
	int				i;
	const char		*val;
}					t_pv;

/*================ parser file ================*/

int					count_args_in_command(t_token *tokens, int start, int end);
int					append_char(char **dst, int *cap, int *len, char c);
int					append_str(char **dst, int *cap, int *len, const char *s);
int					pv_init(t_pv *s, const char *val);
void				pv_free(t_pv *s);
int					pv_append_exit_status(t_pv *s);
int					pv_handle_single(t_pv *s);
int					pv_handle_double(t_pv *s);
int					pv_handle_unquoted_char(t_pv *s);
char				*process_token_value(const char *val);
void				add_arg_to_command(t_command *cmd, char *arg,
						int *arg_index);
int					prepare_args_array(t_ps *s);
void				handle_word_token(t_ps *s, int i);
int					handle_redir_token(t_ps *s, int i);
void				parse_single_command(t_token *tokens, int start, int end,
						t_command *cmd);
t_pipeline			*alloc_pipeline(int pipe_count);
int					alloc_commands_array(t_pipeline *p);
void				populate_commands(t_pipeline *p, t_token *tokens, int tc,
						t_gc *gc);
t_pipeline			*parse_tokens(t_token *tokens, int token_count, t_gc *gc);

/*===================== syntax ====================*/

int					is_redirection_token(t_token_type type);
int					validate_pipe_syntax(t_token *tokens, int token_count);
void				print_redir_follow_error(t_token *tokens, int idx);
int					check_redir_has_word_target(t_token *tokens, int i,
						int token_count);
int					validate_redirection_syntax(t_token *tokens,
						int token_count);
int					token_counts_as_word(t_token *tokens, int idx);
int					validate_empty_commands(t_token *tokens, int token_count);

/*===================== tokenz =====================*/

char				*extract_word(char *input, int start, int len);
void				free_tokens(t_token *tokens, int count);
int					init_state(t_tstate *s);
int					ensure_cap(t_tstate *s);
int					add_token(t_tstate *s, t_token_type type, char *tmp,
						int pos);
int					process_op(t_tstate *s, char *input);
int					process_word(t_tstate *s, char *input);
t_token				*cleanup_and_null(t_tstate *s);

/*===================== utils =======================*/

t_token_type		op_type_pipe(int *length);
t_token_type		op_type_lt(const char *s, int *length);
t_token_type		op_type_gt(const char *s, int *length);
int					validate_op_args(char *str, int *length);

/* Existing functions */
int					is_whitespace(char c);
int					is_operator_char(char c);
int					is_quote(char c);
int					is_valid_var_char(char c);
int					find_quote_end(char *input, int start, char quote_char);
int					get_word_length(char *input, int start);
int					get_quoted_word_length(char *input, int start);
char				*extract_word(char *input, int start, int len);
t_token				create_token(t_token_type type, char *value, int pos);
t_token_type		get_operator_type(char *str, int *length);
int					skip_whitespace(char *input, int i);
void				free_tokens(t_token *tokens, int count);
t_token				*tokenize(char *input, int *token_count);

/* Parser functions */
t_pipeline			*parse_tokens(t_token *tokens, int token_count, t_gc *gc);
t_command			*init_command(t_gc *gc);
void				free_command(t_command *cmd);
void				free_command_content(t_command *cmd);
void				free_pipeline(t_pipeline *pipeline);
int					count_pipes(t_token *tokens, int token_count);
void				print_pipeline(t_pipeline *pipeline);

/* Redirection functions */
t_redir				*create_redirection(t_redir_type type, char *filename);
void				add_redirection(t_command *cmd, t_redir *redir);
void				free_redirections(t_redir *redirections);
t_redir_type		token_to_redir_type(t_token_type token_type);
		/* ADDED THIS LINE */

/* Syntax validation functions */
int					validate_syntax(t_token *tokens, int token_count);
void				print_syntax_error(char *error_msg, char *token);

/*////////////////////executer//////////////////*/
/* ========================== env ============================ */

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}					t_env;

t_env				*env_init(char **envp, t_gc *gc);
void				creat_list(t_env **head, char *key, char *value, t_gc *gc);
void				update_env(t_env *env_list, char *key, char *value,
						t_gc *gc);
char				*get_env_value(t_env *env_list, char *arg, t_gc *gc);
int					env_size(t_env *env);
void				print_exported_vars(t_env *env_list);
t_env				*create_env_node_internal(char *key, char *value, t_gc *gc);
void				append_env_node(t_env **head, t_env *node);
// t_env	*env_init(char **envp);
// void	env_add_back(t_env **head, const char *key, const char *value);
// char	*get_env_value(t_env *env_list, char *arg);
// // void	update_env(t_env *env, const char *key, const char *value);
// void	update_env(t_env *env_list, char *key, char *value);
// char	**env_list_to_array(t_env *env);

/* ======================== builtins =================t_command;======== */

int					builtin_cd(char **args, t_env *env, t_gc *gc);
int					builtin_echo(char **args);
int					builtin_pwd(char **args);
int					builtin_env(t_env *env);
int					builtin_export(t_env **env_list, char **args, t_gc *gc);
int					builtin_unset(t_env **env_list, char **args);
int					builtin_exit(char **args, t_env *env, t_gc *gc);

int					dispatch_builtin(t_command *cmd, t_env *env, t_gc *gc);

/* ========================== exec =========================== */

int					execute_pipeline(t_pipeline *pipeline, t_env *env,
						t_gc *gc);
void				execute_command_struct(t_command *cmd, t_env *env,
						t_gc *gc);
int					handle_redirections(t_command *cmd, t_gc *gc);
int					open_for_output(const char *file, int append);
int					open_for_input(const char *file);
int					process_heredoc(char *delimiter, t_gc *gc);

typedef struct s_fork_ctx
{
	int				i;
	int				cmd_count;
	int				pipefd[2];
	int				tmpfd;
	t_pipeline		*pipeline;
	t_env			*env;
	t_gc			*gc;
}					t_fork_ctx;

typedef struct s_run_ctx
{
	t_pipeline		*pipeline;
	t_env			*env;
	t_gc			*gc;
	pid_t			*pids;
	int				*tmpfd;
}					t_run_ctx;

/* Public helpers used across files */
int					env_size(t_env *env);
char				**env_list_to_array(t_env *env, t_gc *gc);
char				*find_executable(t_command *cmd, t_env *env_list, t_gc *gc);
void				execute_command_struct(t_command *cmd, t_env *env_list,
						t_gc *gc);
int					dispatch_builtin(t_command *cmd, t_env *env, t_gc *gc);
int					execute_pipeline(t_pipeline *pipeline, t_env *env,
						t_gc *gc);
int					cleanup_fork_error(int last, int pipefd[2], int *tmpfd);
void				parent_shift_fds(int last, int pipefd[2], int *tmpfd);
int					run_children_loop(t_run_ctx *rctx);
int					run_loop_iteration(t_run_ctx *rctx, int i, int pipefd[2]);
// /* ================= exec pipe ========================================= */
int					cleanup_pipe_error(int *tmpfd);
int					open_pipe_if_needed(int last, int pipefd[2]);
int					wait_all_and_collect(pid_t *pids, int count, int sig);
int					child_setup_io(int i, int cmd_count, int pipefd[2],
						int tmpfd);
int					create_pipe_safe(int pipefd[2]);

/* ========================== utils ========================== */

void				safe_close(int *fd);
int					redirect_fd(int from, int to);
void				free_split(char **tab);
void				perror_fn(const char *ctx, const char *name);
void				free_env_array(char **env_array);
void				freeeargs(char **args, char *line);

/* exit status global accessor */
int					get_exit_status(void);
void				set_exit_status(int status);

/* signals */
void				setup_signals_interactive(void);
void				setup_signals_child(void);

void				setup_signals_parent_wait(void);

#endif