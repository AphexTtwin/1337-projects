/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 07:58:11 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:20:52 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Initialize a command structure */
t_command	*init_command(t_gc *gc)
{
	t_command	*cmd;

	cmd = gc_malloc(gc, sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->redirections = NULL;
	return (cmd);
}

/* Helpers to count pipes/args unchanged */
int	count_pipes(t_token *tokens, int token_count)
{
	int	pipes;
	int	i;

	pipes = 0;
	i = 0;
	while (i < token_count)
	{
		if (tokens[i].type == TOKEN_PIPE)
			pipes++;
		i++;
	}
	return (pipes);
}

int	count_args_in_command(t_token *tokens, int start, int end)
{
	int	count;
	int	i;

	count = 0;
	i = start;
	while (i < end)
	{
		if (tokens[i].type == TOKEN_WORD)
		{
			if (i > start && (tokens[i - 1].type == TOKEN_REDIRECT_IN
					|| tokens[i - 1].type == TOKEN_REDIRECT_OUT || tokens[i
						- 1].type == TOKEN_REDIRECT_APPEND || tokens[i
						- 1].type == TOKEN_HERE_DOC))
			{
				i++;
				continue ;
			}
			count++;
		}
		i++;
	}
	return (count);
}

/* append helpers for building normalized argument string */
int	append_char(char **dst, int *cap, int *len, char c)
{
	char	*n;

	if (*len + 1 >= *cap)
	{
		*cap *= 2;
		n = malloc(*cap);
		if (!n)
			return (-1);
		ft_memcpy(n, *dst, *len);
		free(*dst);
		*dst = n;
	}
	(*dst)[(*len)++] = c;
	(*dst)[*len] = '\0';
	return (0);
}

int	append_str(char **dst, int *cap, int *len, const char *s)
{
	while (*s)
	{
		if (append_char(dst, cap, len, *s) < 0)
			return (-1);
		s++;
	}
	return (0);
}
