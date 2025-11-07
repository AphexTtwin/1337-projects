/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenz1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:07:10 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:23:23 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Extract substring [start, start+len). Return malloc'd string. */
char	*extract_word(char *input, int start, int len)
{
	char	*word;
	int		j;

	if (len < 0)
		return (NULL);
	word = malloc((len + 1) * sizeof(char));
	if (!word)
		return (NULL);
	j = 0;
	while (j < len)
	{
		word[j] = input[start + j];
		j++;
	}
	word[j] = '\0';
	return (word);
}

/* Duplicate value into token struct (caller may free value). */
t_token	create_token(t_token_type type, char *value, int position)
{
	t_token	token;

	token.type = type;
	if (value)
		token.value = ft_strdup(value);
	else
		token.value = NULL;
	token.position = position;
	return (token);
}

/* Free tokens values (count entries) and the array itself. */
void	free_tokens(t_token *tokens, int count)
{
	int	j;

	if (!tokens)
		return ;
	j = 0;
	while (j < count)
	{
		if (tokens[j].value)
			free(tokens[j].value);
		j++;
	}
	free(tokens);
}

/* init tokenizer state and allocate initial array */
int	init_state(t_tstate *s)
{
	s->cap = 100;
	s->tokens = malloc(sizeof(t_token) * s->cap);
	if (!s->tokens)
		return (0);
	s->count = 0;
	s->i = 0;
	return (1);
}

/* grow array when needed */
int	ensure_cap(t_tstate *s)
{
	int		newcap;
	t_token	*newt;

	if (s->count < s->cap - 1)
		return (1);
	newcap = s->cap * 2;
	newt = malloc(sizeof(t_token) * newcap);
	if (!newt)
		return (0);
	ft_memcpy(newt, s->tokens, sizeof(t_token) * s->count);
	free(s->tokens);
	s->tokens = newt;
	s->cap = newcap;
	return (1);
}
