/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenz.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:21:52 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:22:00 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* add token from tmp string into state, checking allocation */
int	add_token(t_tstate *s, t_token_type type, char *tmp, int pos)
{
	s->tokens[s->count] = create_token(type, tmp, pos);
	if (!s->tokens[s->count].value)
	{
		free_tokens(s->tokens, s->count);
		return (-1);
	}
	s->count++;
	return (1);
}

/* handle operator token at s->i */
int	process_op(t_tstate *s, char *input)
{
	t_token_type	type;
	int				len;
	char			*tmp;

	type = get_operator_type(&input[s->i], &len);
	tmp = extract_word(input, s->i, len);
	if (!tmp)
	{
		free_tokens(s->tokens, s->count);
		return (-1);
	}
	if (add_token(s, type, tmp, s->i) < 0)
	{
		free(tmp);
		return (-1);
	}
	free(tmp);
	s->i += len;
	return (1);
}

/* handle word token at s->i */
int	process_word(t_tstate *s, char *input)
{
	int		len;
	char	*tmp;

	len = get_word_length(input, s->i);
	if (len == -1)
	{
		printf("minishell: syntax error: unexpected end of input\n");
		set_exit_status(2);
		free_tokens(s->tokens, s->count);
		return (-1);
	}
	tmp = extract_word(input, s->i, len);
	if (!tmp)
	{
		free_tokens(s->tokens, s->count);
		return (-1);
	}
	if (add_token(s, TOKEN_WORD, tmp, s->i) < 0)
	{
		free(tmp);
		return (-1);
	}
	free(tmp);
	s->i += len;
	return (1);
}

/* small helper for ensure_cap failure cleanup */
t_token	*cleanup_and_null(t_tstate *s)
{
	free_tokens(s->tokens, s->count);
	return (NULL);
}

/* Tokenize input into malloc'd tokens array; set token_count */
t_token	*tokenize(char *input, int *token_count)
{
	t_tstate	st;

	if (!input || !token_count || !init_state(&st))
		return (NULL);
	while (input[st.i])
	{
		st.i = skip_whitespace(input, st.i);
		if (!input[st.i])
			break ;
		if (!ensure_cap(&st))
			return (cleanup_and_null(&st));
		if (is_operator_char(input[st.i]))
		{
			if (process_op(&st, input) < 0)
				return (NULL);
		}
		else
		{
			if (process_word(&st, input) < 0)
				return (NULL);
		}
	}
	*token_count = st.count;
	return (st.tokens);
}
