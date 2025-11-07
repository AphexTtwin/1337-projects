/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_cleanup.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 23:01:19 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 23:21:40 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/* Cleanup after fork error: close created pipe and tmpfd, restore signals. */
int	cleanup_fork_error(int last, int pipefd[2], int *tmpfd)
{
	perror("fork");
	if (!last)
	{
		close(pipefd[0]);
		close(pipefd[1]);
	}
	if (*tmpfd != -1)
		close(*tmpfd);
	setup_signals_interactive();
	return (1);
}

/* Parent: shift file descriptors after a child was forked. */
void	parent_shift_fds(int last, int pipefd[2], int *tmpfd)
{
	if (*tmpfd != -1)
		safe_close(tmpfd);
	if (!last)
	{
		safe_close(&pipefd[1]);
		*tmpfd = pipefd[0];
	}
}
