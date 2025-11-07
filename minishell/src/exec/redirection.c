/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:30:10 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 00:09:03 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	process_heredoc_node(t_redir *r, t_gc *gc)
{
	int	fd;

	if (!r)
		return (-1);
	if (r->heredoc_fd != -1)
		return (0);
	fd = process_heredoc(r->filename, gc);
	if (fd == -1)
	{
		perror_fn("heredoc", r->filename);
		return (-1);
	}
	r->heredoc_fd = fd;
	return (0);
}

static int	open_heredoc_fd(t_redir *r, t_gc *gc)
{
	int	fd;

	if (r->heredoc_fd != -1)
	{
		fd = dup(r->heredoc_fd);
		if (fd == -1)
			perror_fn("dup", r->filename);
		return (fd);
	}
	fd = process_heredoc(r->filename, gc);
	if (fd == -1)
		perror_fn("heredoc", r->filename);
	return (fd);
}

static int	open_redirection_node(t_redir *r, t_gc *gc)
{
	int	fd;

	(void)gc;
	fd = -1;
	if (r->type == REDIR_INPUT)
		fd = open_for_input(r->filename);
	else if (r->type == REDIR_OUTPUT)
		fd = open_for_output(r->filename, 0);
	else if (r->type == REDIR_APPEND)
		fd = open_for_output(r->filename, 1);
	else if (r->type == REDIR_HEREDOC)
		fd = open_heredoc_fd(r, gc);
	return (fd);
}

static int	apply_redirection_fd(t_redir *r, int fd)
{
	int	target;

	if (r->type == REDIR_OUTPUT || r->type == REDIR_APPEND)
		target = STDOUT_FILENO;
	else
		target = STDIN_FILENO;
	if (redirect_fd(fd, target) < 0)
	{
		safe_close(&fd);
		return (1);
	}
	safe_close(&fd);
	return (0);
}

/* Main handler: two passes to safely support multiple heredocs.
 * 1) First pass: process all heredocs and store read fds in nodes.
 * 2) Second pass: open/dup and apply each redirection in order.
 */
int	handle_redirections(t_command *cmd, t_gc *gc)
{
	t_redir	*r;
	int		fd;

	r = cmd->redirections;
	while (r)
	{
		if (r->type == REDIR_HEREDOC)
		{
			if (process_heredoc_node(r, gc) < 0)
				return (1);
		}
		r = r->next;
	}
	r = cmd->redirections;
	while (r)
	{
		fd = open_redirection_node(r, gc);
		if (fd < 0)
			return (1);
		if (apply_redirection_fd(r, fd))
			return (1);
		r = r->next;
	}
	return (0);
}
