/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 04:55:14 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/27 23:20:46 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Validate redirection usage: every redirection must be followed by a word.
   This function preserves the original logic but delegates checks to small
   helpers so each function meets the 42 Norm constraints. */
int	validate_redirection_syntax(t_token *tokens, int token_count)
{
	int	i;

	i = 0;
	while (i < token_count)
	{
		if (is_redirection_token(tokens[i].type))
		{
			if (!check_redir_has_word_target(tokens, i, token_count))
				return (0);
			i++;
		}
		i++;
	}
	return (1);
}

/* Return 1 if tokens[idx] is a genuine command word.
   A word that is a redirection target (preceded by a redir token)
   does not count as a command word. */
int	token_counts_as_word(t_token *tokens, int idx)
{
	if (tokens[idx].type != TOKEN_WORD)
		return (0);
	if (idx > 0 && is_redirection_token(tokens[idx - 1].type))
		return (0);
	return (1);
}

/* Ensure that between every pair of pipes there is at least one
   non-redirection word (i.e. a real command). Preserve original
   error messages and behavior. */
int	validate_empty_commands(t_token *tokens, int token_count)
{
	int	i;
	int	has_word_in_command;

	has_word_in_command = 0;
	i = 0;
	while (i < token_count)
	{
		if (tokens[i].type == TOKEN_PIPE)
		{
			if (!has_word_in_command)
			{
				print_syntax_error(NULL, "|");
				return (0);
			}
			has_word_in_command = 0;
		}
		else if (token_counts_as_word(tokens, i))
			has_word_in_command = 1;
		i++;
	}
	return (1);
}

int	validate_syntax(t_token *tokens, int token_count)
{
	if (token_count == 0)
		return (1);
	if (!validate_pipe_syntax(tokens, token_count))
		return (0);
	if (!validate_redirection_syntax(tokens, token_count))
		return (0);
	if (!validate_empty_commands(tokens, token_count))
		return (0);
	return (1);
}
