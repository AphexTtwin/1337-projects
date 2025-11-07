/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:31:49 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 23:54:25 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/* Create a pipe and return 0 on success, -1 on failure. */
static int	create_heredoc_pipe(int pipefd[2])
{
	if (pipe(pipefd) == -1)
		return (-1);
	return (0);
}

/* Read lines from readline() until delimiter or EOF/interrupt.
 * Writes lines to pipefd[1]. Returns 0 on normal completion, -1 on interrupt.
 */
static int	heredoc_read_loop(const char *delimiter, int pipefd[2])
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			if (get_exit_status() == 130)
				return (-1);
			break ;
		}
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		write(pipefd[1], line, ft_strlen(line));
		write(pipefd[1], "\n", 1);
		free(line);
	}
	return (0);
}

/* Main entry: create pipe, perform reads,
	set exit status and return read end fd. */
int	process_heredoc(char *delimiter, t_gc *gc)
{
	int	pipefd[2];
	int	ret;

	(void)gc;
	if (create_heredoc_pipe(pipefd) == -1)
		return (-1);
	ret = heredoc_read_loop(delimiter, pipefd);
	if (ret == -1)
	{
		safe_close(&pipefd[1]);
		safe_close(&pipefd[0]);
		set_exit_status(130);
		return (-1);
	}
	close(pipefd[1]);
	set_exit_status(0);
	return (pipefd[0]);
}
