/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   piplen_fds.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 23:00:41 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 21:14:08 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/* Safely create a pipe and print perror on failure. */
int	create_pipe_safe(int pipefd[2])
{
	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (-1);
	}
	return (0);
}

/* Redirect child's input/output according to tmpfd and pipefd. */
int	child_setup_io(int i, int cmd_count, int pipefd[2], int tmpfd)
{
	if (tmpfd != -1)
	{
		if (redirect_fd(tmpfd, STDIN_FILENO) < 0)
			return (-1);
		safe_close(&tmpfd);
	}
	if (i != cmd_count - 1)
	{
		if (redirect_fd(pipefd[1], STDOUT_FILENO) < 0)
			return (-1);
		safe_close(&pipefd[1]);
		safe_close(&pipefd[0]);
	}
	return (0);
}

/* Wait for all child pids and collect last status mapped to exit code. */
int	wait_all_and_collect(pid_t *pids, int count, int sig)
{
	int	i;
	int	status;
	int	last;

	if (!pids || count <= 0)
		return (1);
	last = 0;
	i = 0;
	while (i < count)
	{
		waitpid(pids[i], &status, 0);
		if (WIFEXITED(status))
			last = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
		{
			sig = WTERMSIG(status);
			if (sig == SIGINT)
				write(STDOUT_FILENO, "\n", 1);
			else if (sig == SIGQUIT)
				write(STDOUT_FILENO, "Quit\n", 5);
			last = 128 + sig;
		}
		i++;
	}
	return (last);
}

/* Create pipe only when not the last command. */
int	open_pipe_if_needed(int last, int pipefd[2])
{
	if (!last)
	{
		if (create_pipe_safe(pipefd) < 0)
			return (-1);
	}
	return (0);
}

/* On pipe error, cleanup tmpfd and restore signals. */
int	cleanup_pipe_error(int *tmpfd)
{
	if (*tmpfd != -1)
		close(*tmpfd);
	setup_signals_interactive();
	return (1);
}
