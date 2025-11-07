/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   big_main.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 20:47:36 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/28 02:17:37 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	dispatch_builtin(t_command *cmd, t_env *env, t_gc *gc); /* in pipeline.c */

static int	handle_builtin_if_possible(t_pipeline *pipeline,
		t_env *env, t_gc *gc)
{
	if (!pipeline || pipeline->has_pipe != 0
		|| !pipeline->commands
		|| pipeline->commands[0].redirections != NULL)
		return (-1);
	return (dispatch_builtin(&pipeline->commands[0], env, gc));
}

static void	cleanup_iteration(char *input, t_token *tokens,
	t_pipeline *pipeline, int token_count)
{
	if (pipeline)
		free_pipeline(pipeline);
	if (tokens)
		free_tokens(tokens, token_count);
	if (input)
		free(input);
}

static void	process_input(char *input, t_env *env, t_gc *gc)
{
	t_token		*tokens;
	t_pipeline	*pipeline;
	int			token_count;
	int			rc;

	tokens = tokenize(input, &token_count);
	if (!tokens)
		return ;
	pipeline = parse_tokens(tokens, token_count, gc);
	if (!pipeline)
		return (free_tokens(tokens, token_count));
	rc = handle_builtin_if_possible(pipeline, env, gc);
	set_exit_status(rc);
	if (rc == -1)
		execute_pipeline(pipeline, env, gc);
	add_history(input);
	cleanup_iteration(input, tokens, pipeline, token_count);
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	t_env	*env;
	t_gc	gc;

	(void)argc;
	(void)argv;
	gc_init(&gc);
	env = env_init(envp, &gc);
	setup_signals_interactive();
	while (1)
	{
		input = readline("minishell$ ");
		if (!input)
			exit(get_exit_status());
		if (*input)
			process_input(input, env, &gc);
		else
			free(input);
	}
	printf("exit\n");
	rl_clear_history();
	gc_free_all(&gc);
	return (0);
}
