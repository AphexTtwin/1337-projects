/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:20:44 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:22:00 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redir	*create_redirection(t_redir_type type, char *filename)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = type;
	redir->filename = ft_strdup(filename);
	redir->heredoc_fd = -1;
	redir->next = NULL;
	if (!redir->filename)
	{
		free(redir);
		return (NULL);
	}
	return (redir);
}

void	add_redirection(t_command *cmd, t_redir *redir)
{
	t_redir	*current;

	if (!cmd || !redir)
		return ;
	if (!cmd->redirections)
	{
		cmd->redirections = redir;
		return ;
	}
	current = cmd->redirections;
	while (current->next)
		current = current->next;
	current->next = redir;
}

void	free_redirections(t_redir *redirections)
{
	t_redir	*current;
	t_redir	*next;

	current = redirections;
	while (current)
	{
		next = current->next;
		if (current->filename)
			free(current->filename);
		if (current->heredoc_fd != -1)
			close(current->heredoc_fd);
		free(current);
		current = next;
	}
}

t_redir_type	token_to_redir_type(t_token_type token_type)
{
	if (token_type == TOKEN_REDIRECT_IN)
		return (REDIR_INPUT);
	else if (token_type == TOKEN_REDIRECT_OUT)
		return (REDIR_OUTPUT);
	else if (token_type == TOKEN_REDIRECT_APPEND)
		return (REDIR_APPEND);
	else if (token_type == TOKEN_HERE_DOC)
		return (REDIR_HEREDOC);
	return (REDIR_INPUT);
}
