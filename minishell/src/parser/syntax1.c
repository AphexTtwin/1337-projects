/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: modryouc <modryouc@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 08:19:00 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/27 08:51:50 by modryouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_syntax_error(char *error_msg, char *token)
{
	if (token)
		printf("minishell: syntax error unexpected token `%s'\n", token);
	else
		printf("minishell: syntax error: %s\n", error_msg);
}

int	is_redirection_token(t_token_type type)
{
	return (type == TOKEN_REDIRECT_IN || type == TOKEN_REDIRECT_OUT
		|| type == TOKEN_REDIRECT_APPEND || type == TOKEN_HERE_DOC);
}

int	validate_pipe_syntax(t_token *tokens, int token_count)
{
	int	i;

	if (tokens[0].type == TOKEN_PIPE)
	{
		print_syntax_error(NULL, "|");
		return (0);
	}
	if (tokens[token_count - 1].type == TOKEN_PIPE)
	{
		print_syntax_error("unexpected end of input", NULL);
		return (0);
	}
	i = 0;
	while (i < token_count - 1)
	{
		if (tokens[i].type == TOKEN_PIPE && tokens[i + 1].type == TOKEN_PIPE)
		{
			print_syntax_error(NULL, "||");
			return (0);
		}
		i++;
	}
	return (1);
}

/* Print an appropriate error when a redirection token is followed by a
   non-word token. Mirrors original behavior and messages. */
void	print_redir_follow_error(t_token *tokens, int idx)
{
	if (tokens[idx + 1].type == TOKEN_PIPE)
		print_syntax_error(NULL, "|");
	else if (is_redirection_token(tokens[idx + 1].type))
		print_syntax_error(NULL, tokens[idx + 1].value);
	else
		print_syntax_error("unexpected token", tokens[idx + 1].value);
}

/* Check that redirection at index i has a valid target (a following word).
   Returns 1 if valid, 0 on error (and prints the correct message). */
int	check_redir_has_word_target(t_token *tokens, int i, int token_count)
{
	if (i == token_count - 1)
	{
		print_syntax_error("unexpected end of input", NULL);
		return (0);
	}
	if (tokens[i + 1].type != TOKEN_WORD)
	{
		print_redir_follow_error(tokens, i);
		return (0);
	}
	return (1);
}
