/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_run.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 23:02:01 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 00:07:25 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Fork and launch a single child using a fork context. */
static pid_t	fork_and_launch(t_fork_ctx *ctx)
{
	pid_t	pid;
	int		ret;

	pid = fork();
	if (pid < 0)
		return (-1);
	if (pid == 0)
	{
		setup_signals_child();
		if (child_setup_io(ctx->i, ctx->cmd_count, ctx->pipefd, ctx->tmpfd) < 0)
			exit(1);
		if (ctx->pipeline->commands[ctx->i].redirections
			&& handle_redirections(&ctx->pipeline->commands[ctx->i], ctx->gc))
			exit(1);
		ret = dispatch_builtin(&ctx->pipeline->commands[ctx->i],
				ctx->env, ctx->gc);
		if (ret == -1)
		{
			execute_command_struct(&ctx->pipeline->commands[ctx->i],
				ctx->env, ctx->gc);
			exit(1);
		}
		exit(ret);
	}
	return (pid);
}

/* Fill fork context structure for a given iteration. */
void	setup_fork_ctx(t_fork_ctx *fctx, t_run_ctx *rctx, int i, int pipefd[2])
{
	fctx->i = i;
	fctx->cmd_count = rctx->pipeline->cmd_count;
	fctx->pipefd[0] = pipefd[0];
	fctx->pipefd[1] = pipefd[1];
	fctx->tmpfd = *(rctx->tmpfd);
	fctx->pipeline = rctx->pipeline;
	fctx->env = rctx->env;
	fctx->gc = rctx->gc;
}

/* Run one iteration of the children loop (create pipe, fork child,
 handle errors). */
int	run_loop_iteration(t_run_ctx *rctx, int i, int pipefd[2])
{
	int			last;
	t_fork_ctx	fctx;

	last = (i == rctx->pipeline->cmd_count - 1);
	if (open_pipe_if_needed(last, pipefd) < 0)
		return (cleanup_pipe_error(rctx->tmpfd));
	setup_fork_ctx(&fctx, rctx, i, pipefd);
	rctx->pids[i] = fork_and_launch(&fctx);
	if (rctx->pids[i] < 0)
		return (cleanup_fork_error(last, pipefd, rctx->tmpfd));
	parent_shift_fds(last, pipefd, rctx->tmpfd);
	return (0);
}

/* Helper: run children loop, wait for them, restore signals and finalize */
static int	execute_pipeline_finalize(t_run_ctx *rctx, int cmd_count)
{
	int		ret;
	pid_t	*pids;
	int		tmpfd;

	if (run_children_loop(rctx) != 0)
		return (1);
	pids = rctx->pids;
	ret = wait_all_and_collect(pids, cmd_count, 0);
	setup_signals_interactive();
	set_exit_status(ret);
	tmpfd = *(rctx->tmpfd);
	if (tmpfd != -1)
		close(tmpfd);
	return (ret);
}

/* Top-level: validate, allocate pids, init run context, set parent signals,
   then delegate the rest to execute_pipeline_finalize(). */
int	execute_pipeline(t_pipeline *pipeline, t_env *env, t_gc *gc)
{
	pid_t		*pids;
	int			tmpfd;
	int			cmd_count;
	t_run_ctx	rctx;

	if (!pipeline || !pipeline->commands)
		return (1);
	cmd_count = pipeline->cmd_count;
	pids = gc_malloc(gc, sizeof(pid_t) * cmd_count);
	if (!pids)
		return (1);
	setup_signals_parent_wait();
	rctx.pipeline = pipeline;
	rctx.env = env;
	rctx.gc = gc;
	rctx.pids = pids;
	rctx.tmpfd = &tmpfd;
	return (execute_pipeline_finalize(&rctx, cmd_count));
}
